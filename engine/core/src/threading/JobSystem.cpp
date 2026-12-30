// decl
#include <suffer/core/threading/JobSystem.h>

// std
#include <algorithm>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Assert.h>
#include <suffer/core/Profile.h>
#include <suffer/core/os/OS.h>
#include <suffer/core/threading/SpinLock.h>

namespace suffer::core {

namespace {

thread_local const JobSystem* tl_ownerSystem = nullptr;
thread_local std::uint32_t tl_threadIndex = 0;

[[nodiscard]] std::size_t nextPowerOfTwo(std::size_t value) noexcept
{
    return std::bit_ceil(std::max<std::size_t>(value, 2u));
}

}

void JobSystem::GlobalQueue::init(std::size_t capacity)
{
    const std::size_t pow2 = nextPowerOfTwo(capacity);
    buffer.resize(pow2, nullptr);
    mask = pow2 - 1u;
    head = 0;
    tail = 0;
}

bool JobSystem::GlobalQueue::tryPush(Job* job) noexcept
{
    const std::scoped_lock guard{ lock };
    if (tail - head >= buffer.size())
    {
        return false;
    }

    buffer[tail & mask] = job;
    ++tail;
    return true;
}

Job* JobSystem::GlobalQueue::tryPop() noexcept
{
    const std::scoped_lock guard{ lock };
    if (head == tail)
    {
        return nullptr;
    }

    Job* job = buffer[head & mask];
    ++head;
    return job;
}

Scope<JobSystem> JobSystem::create(const JobSystemDesc& desc)
{
    return Scope<JobSystem>{ new JobSystem{ desc } };
}

JobSystem::JobSystem(const JobSystemDesc& desc)
    : m_jobPool{ nextPowerOfTwo(desc.maxJobs) }
    , m_counterPool{ std::max<std::size_t>(desc.maxCounters, 64u) }
{
    const std::size_t queueCapacity = nextPowerOfTwo(desc.maxJobs);
    for (auto& queue : m_globalQueues)
    {
        queue.init(queueCapacity);
    }

    const std::uint32_t count = desc.workerCount > 0u
        ? desc.workerCount
        : std::max(1u, os::getLogicalCoreCount() > 1u ? os::getLogicalCoreCount() - 1u : 1u);

    const std::size_t dequeCapacity = nextPowerOfTwo(desc.workerDequeCapacity);

    m_workers.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i)
    {
        m_workers.push_back(createScope<WorkerState>(i + 1u, dequeCapacity));
    }

    for (auto& worker : m_workers)
    {
        worker->thread = std::thread(&JobSystem::workerMain, this, std::ref(*worker));
    }
}

JobSystem::~JobSystem()
{
    {
        const std::scoped_lock lock{ m_sleepMutex };
        m_stopping.store(true, std::memory_order_release);
    }
    m_sleepCv.notify_all();

    for (auto& worker : m_workers)
    {
        if (worker->thread.joinable())
        {
            worker->thread.join();
        }
    }

    // Drain any jobs still sitting in queues before pool destruction
    while (tryExecuteOneJob(0u, true))
    {
    }
}

std::uint32_t JobSystem::currentThreadIndex() const noexcept
{
    return (tl_ownerSystem == this) ? tl_threadIndex : 0u;
}

JobCounter* JobSystem::acquireCounter(std::int32_t initialCount)
{
    const std::scoped_lock guard{ m_counterPoolLock };
    JobCounter* counter = m_counterPool.create(initialCount);
    SUFFER_ASSERT(counter != nullptr, "JobSystem counter pool exhausted!");
    return counter;
}

void JobSystem::releaseCounter(JobCounter* counter) noexcept
{
    if (counter == nullptr)
    {
        return;
    }

    const std::scoped_lock guard{ m_counterPoolLock };
    m_counterPool.destroy(counter);
}

Job* JobSystem::allocateJob()
{
    const std::uint32_t threadIdx = currentThreadIndex();

    for (;;)
    {
        {
            const std::scoped_lock guard{ m_jobPoolLock };
            if (Job* job = m_jobPool.create())
            {
                return job;
            }
        }

        // Pool temporarily saturated: help complete existing work instead of failing
        if (!tryExecuteOneJob(threadIdx, false))
        {
            std::this_thread::yield();
        }
    }
}

void JobSystem::freeJob(Job* job) noexcept
{
    const std::scoped_lock guard{ m_jobPoolLock };
    m_jobPool.destroy(job);
}

void JobSystem::enqueueJob(Job* job)
{
    const std::uint32_t threadIdx = currentThreadIndex();
    bool pushed = false;

    // Fast path: high-priority child jobs spawned by a worker go into its local Chase-Lev deque
    if (threadIdx > 0u && job->priority == JobPriority::High)
    {
        pushed = m_workers[threadIdx - 1u]->deque.pushBottom(job);
    }

    if (!pushed)
    {
        const auto priorityIdx = static_cast<std::size_t>(job->priority);
        while (!m_globalQueues[priorityIdx].tryPush(job))
        {
            if (!tryExecuteOneJob(threadIdx, false))
            {
                std::this_thread::yield();
            }
        }
    }

    m_queuedJobs.fetch_add(1, std::memory_order_seq_cst);
    wakeOneWorker();
}

void JobSystem::wakeOneWorker()
{
    if (m_sleepingWorkers.load(std::memory_order_seq_cst) > 0)
    {
        {
            const std::scoped_lock lock{ m_sleepMutex };
        }
        m_sleepCv.notify_one();
    }
}

void JobSystem::decrementCounter(JobCounter* counter)
{
    if (counter == nullptr)
    {
        return;
    }

    const std::int32_t prev = counter->m_remaining.fetch_sub(1, std::memory_order_acq_rel);
    SUFFER_ASSERT(prev > 0, "JobCounter underflow!");

    if (prev == 1)
    {
        Job* continuations = nullptr;
        {
            const std::scoped_lock lock{ counter->m_continuationLock };
            if (counter->m_remaining.load(std::memory_order_acquire) == 0)
            {
                continuations = std::exchange(counter->m_continuationsHead, nullptr);
            }
        }

        while (continuations != nullptr)
        {
            Job* next = continuations->nextContinuation;
            continuations->nextContinuation = nullptr;
            enqueueJob(continuations);
            continuations = next;
        }
    }
}

void JobSystem::executeJob(Job* job, std::uint32_t threadIndex)
{
    JobCounter* counter = job->counter;
    job->invoke(job->storage, threadIndex);

    // Return Job to pool BEFORE signaling counter so wait() callers can safely destroy JobSystem
    freeJob(job);
    decrementCounter(counter);
}

Job* JobSystem::popNextJob(std::uint32_t threadIndex, bool allowBackground)
{
    // 1. Own local Chase-Lev deque (LIFO, hot in L1 cache)
    if (threadIndex > 0u)
    {
        if (Job* job = m_workers[threadIndex - 1u]->deque.popBottom())
        {
            m_queuedJobs.fetch_sub(1, std::memory_order_relaxed);
            return job;
        }
    }

    // 2. Global High priority queue
    if (Job* job = m_globalQueues[static_cast<std::size_t>(JobPriority::High)].tryPop())
    {
        m_queuedJobs.fetch_sub(1, std::memory_order_relaxed);
        return job;
    }

    // 3. Global Normal priority queue
    if (Job* job = m_globalQueues[static_cast<std::size_t>(JobPriority::Normal)].tryPop())
    {
        m_queuedJobs.fetch_sub(1, std::memory_order_relaxed);
        return job;
    }

    // 4. Steal from another worker's Chase-Lev deque (FIFO)
    const std::size_t count = m_workers.size();
    if (count > 0u)
    {
        thread_local std::uint32_t stealSeed = 0x9E3779B9u;
        stealSeed = stealSeed * 1664525u + 1013904223u;
        const std::size_t startIdx = static_cast<std::size_t>(stealSeed) % count;

        for (std::size_t attempt = 0; attempt < count; ++attempt)
        {
            const std::size_t victimIdx = (startIdx + attempt) % count;
            if (threadIndex > 0u && victimIdx == static_cast<std::size_t>(threadIndex - 1u))
            {
                continue;
            }

            if (Job* job = m_workers[victimIdx]->deque.stealTop())
            {
                m_queuedJobs.fetch_sub(1, std::memory_order_relaxed);
                return job;
            }
        }
    }

    // 5. Global Background priority queue (only when allowed!)
    if (allowBackground)
    {
        if (Job* job = m_globalQueues[static_cast<std::size_t>(JobPriority::Background)].tryPop())
        {
            m_queuedJobs.fetch_sub(1, std::memory_order_relaxed);
            return job;
        }
    }

    return nullptr;
}

bool JobSystem::tryExecuteOneJob(std::uint32_t threadIndex, bool allowBackground)
{
    if (Job* job = popNextJob(threadIndex, allowBackground))
    {
        executeJob(job, threadIndex);
        return true;
    }

    return false;
}

void JobSystem::wait(JobCounter& counter, bool allowBackground)
{
    SUFFER_PROFILE_ZONE_N("JobSystem::Wait");

    const std::uint32_t threadIdx = currentThreadIndex();

    while (counter.remaining() > 0)
    {
        if (!tryExecuteOneJob(threadIdx, allowBackground))
        {
            std::this_thread::yield();
        }
    }
}

void JobSystem::workerMain(WorkerState& worker)
{
    tl_ownerSystem = this;
    tl_threadIndex = worker.index;

    const std::string threadName = std::format("JobWorker #{}", worker.index);
    os::setCurrentThreadName(threadName);
    SUFFER_PROFILE_THREAD(threadName.c_str());

    constexpr std::uint32_t maxIdleSpins = 32;
    std::uint32_t idleSpins = 0;

    while (!m_stopping.load(std::memory_order_acquire))
    {
        if (tryExecuteOneJob(worker.index, true))
        {
            idleSpins = 0;
            continue;
        }

        if (idleSpins < maxIdleSpins)
        {
            detail::cpuRelax();
            ++idleSpins;
            continue;
        }

        std::unique_lock lock{ m_sleepMutex };
        m_sleepingWorkers.fetch_add(1, std::memory_order_seq_cst);
        m_sleepCv.wait(lock, [this]()
            {
                return m_stopping.load(std::memory_order_acquire)
                    || m_queuedJobs.load(std::memory_order_seq_cst) > 0;
            });
        m_sleepingWorkers.fetch_sub(1, std::memory_order_relaxed);
        idleSpins = 0;
    }

    tl_ownerSystem = nullptr;
    tl_threadIndex = 0;
}

}
