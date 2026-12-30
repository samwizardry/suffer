#pragma once

// std
#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Assert.h>
#include <suffer/core/memory/PoolAllocator.h>
#include <suffer/core/threading/SpinLock.h>
#include <suffer/core/threading/WorkStealingDeque.h>

namespace suffer::core {

enum class JobPriority : std::uint8_t
{
    High = 0,       // Critical frame path: physics, transforms, culling
    Normal = 1,     // Regular compute work: AI, pathfinding
    Background = 2  // Low-priority background: asset decompression, parsing
};

class JobCounter;

struct Job
{
    static constexpr std::size_t InlineStorageBytes = 96;
    using InvokeFn = void(*)(void* storage, std::uint32_t threadIndex);

    InvokeFn invoke{ nullptr };
    JobCounter* counter{ nullptr };
    Job* nextContinuation{ nullptr };
    JobPriority priority{ JobPriority::High };
    [[maybe_unused]] std::byte reserved[7]{};
    alignas(std::uint64_t) std::byte storage[InlineStorageBytes]{};
};

static_assert(sizeof(Job) == 128);

class JobCounter
{
    friend class JobSystem;

private:
    std::atomic<std::int32_t> m_remaining{ 0 };
    SpinLock m_continuationLock{};
    Job* m_continuationsHead{ nullptr };

public:
    explicit JobCounter(std::int32_t initialCount = 0) noexcept
        : m_remaining{ initialCount }
    {
    }

    ~JobCounter() noexcept
    {
        SUFFER_ASSERT(m_remaining.load(std::memory_order_acquire) == 0,
            "JobCounter destroyed while jobs are still pending!");
        SUFFER_ASSERT(m_continuationsHead == nullptr,
            "JobCounter destroyed with pending continuations!");
    }

    JobCounter(const JobCounter&) = delete;
    JobCounter& operator=(const JobCounter&) = delete;
    JobCounter(JobCounter&&) = delete;
    JobCounter& operator=(JobCounter&&) = delete;

    [[nodiscard]] std::int32_t remaining() const noexcept
    {
        return m_remaining.load(std::memory_order_acquire);
    }

    [[nodiscard]] bool isComplete() const noexcept
    {
        return remaining() == 0;
    }
};

struct ParallelForRange
{
    std::uint32_t begin{ 0 };
    std::uint32_t end{ 0 };
    std::uint32_t threadIndex{ 0 };
};

struct JobSystemDesc
{
    std::uint32_t workerCount{ 0 };          // 0 = auto: max(1, logicalCores - 1)
    std::size_t maxJobs{ 8192 };             // Pool capacity (power of two)
    std::size_t maxCounters{ 1024 };         // Counter pool capacity
    std::size_t workerDequeCapacity{ 1024 }; // Per-worker Chase-Lev capacity (power of two)
};

class JobSystem
{
private:
    struct GlobalQueue
    {
        SpinLock lock{};
        std::vector<Job*> buffer;
        std::size_t mask{ 0 };
        std::size_t head{ 0 };
        std::size_t tail{ 0 };

        void init(std::size_t capacity);
        [[nodiscard]] bool tryPush(Job* job) noexcept;
        [[nodiscard]] Job* tryPop() noexcept;
    };

    struct WorkerState
    {
        std::uint32_t index{ 0 };
        WorkStealingDeque<Job> deque;
        std::thread thread;

        WorkerState(std::uint32_t workerIndex, std::size_t dequeCapacity)
            : index{ workerIndex }
            , deque{ dequeCapacity }
        {
        }
    };

    static constexpr std::size_t PriorityCount = 3;

    std::vector<Scope<WorkerState>> m_workers;
    std::array<GlobalQueue, PriorityCount> m_globalQueues;

    SpinLock m_jobPoolLock{};
    ObjectPool<Job> m_jobPool;

    SpinLock m_counterPoolLock{};
    ObjectPool<JobCounter> m_counterPool;

    std::atomic<std::int64_t> m_queuedJobs{ 0 };
    std::atomic<std::int32_t> m_sleepingWorkers{ 0 };
    std::atomic<bool> m_stopping{ false };

    std::mutex m_sleepMutex;
    std::condition_variable m_sleepCv;

    explicit JobSystem(const JobSystemDesc& desc);

    [[nodiscard]] Job* allocateJob();
    void freeJob(Job* job) noexcept;
    void enqueueJob(Job* job);
    void decrementCounter(JobCounter* counter);
    void executeJob(Job* job, std::uint32_t threadIndex);
    [[nodiscard]] Job* popNextJob(std::uint32_t threadIndex, bool allowBackground);
    [[nodiscard]] bool tryExecuteOneJob(std::uint32_t threadIndex, bool allowBackground);
    void wakeOneWorker();
    void workerMain(WorkerState& worker);

    template <typename Fn>
    [[nodiscard]] Job* createJob(Fn&& fn, JobCounter* counter, JobPriority priority)
    {
        using DecayedFn = std::decay_t<Fn>;
        static_assert(sizeof(DecayedFn) <= Job::InlineStorageBytes,
            "Job functor exceeds inline storage (96 bytes). Capture fewer variables or pass a pointer.");
        static_assert(alignof(DecayedFn) <= alignof(std::uint64_t),
            "Job functor alignment exceeds 8 bytes.");
        static_assert(std::is_trivially_destructible_v<DecayedFn>,
            "Job functor must be trivially destructible (zero-allocation inline job).");

        Job* job = allocateJob();
        job->counter = counter;
        job->nextContinuation = nullptr;
        job->priority = priority;
        job->invoke = [](void* storage, [[maybe_unused]] std::uint32_t threadIndex)
            {
                auto& callable = *reinterpret_cast<DecayedFn*>(storage);
                if constexpr (std::is_invocable_v<DecayedFn&, std::uint32_t>)
                {
                    callable(threadIndex);
                }
                else
                {
                    callable();
                }
            };

        std::construct_at(reinterpret_cast<DecayedFn*>(job->storage), std::forward<Fn>(fn));
        return job;
    }

public:
    [[nodiscard]] static Scope<JobSystem> create(const JobSystemDesc& desc = {});
    ~JobSystem();

    JobSystem(const JobSystem&) = delete;
    JobSystem& operator=(const JobSystem&) = delete;
    JobSystem(JobSystem&&) = delete;
    JobSystem& operator=(JobSystem&&) = delete;

    [[nodiscard]] std::uint32_t workerCount() const noexcept
    {
        return static_cast<std::uint32_t>(m_workers.size());
    }

    // 0 = Main/external thread, 1..workerCount() = JobSystem worker threads
    [[nodiscard]] std::uint32_t currentThreadIndex() const noexcept;

    [[nodiscard]] JobCounter* acquireCounter(std::int32_t initialCount = 0);
    void releaseCounter(JobCounter* counter) noexcept;

    template <typename Fn>
    void dispatch(Fn&& fn, JobCounter* counter = nullptr, JobPriority priority = JobPriority::High)
    {
        if (counter != nullptr)
        {
            counter->m_remaining.fetch_add(1, std::memory_order_relaxed);
        }

        Job* job = createJob(std::forward<Fn>(fn), counter, priority);
        enqueueJob(job);
    }

    template <typename Fn>
    void dispatchAfter(JobCounter& waitOn, Fn&& fn, JobCounter* signalCounter = nullptr, JobPriority priority = JobPriority::High)
    {
        if (signalCounter != nullptr)
        {
            signalCounter->m_remaining.fetch_add(1, std::memory_order_relaxed);
        }

        Job* job = createJob(std::forward<Fn>(fn), signalCounter, priority);

        bool dispatchNow = false;
        {
            const std::scoped_lock lock{ waitOn.m_continuationLock };
            if (waitOn.m_remaining.load(std::memory_order_acquire) == 0)
            {
                dispatchNow = true;
            }
            else
            {
                job->nextContinuation = waitOn.m_continuationsHead;
                waitOn.m_continuationsHead = job;
            }
        }

        if (dispatchNow)
        {
            enqueueJob(job);
        }
    }

    // If counter == nullptr: waits synchronously (with work-helping) until all batches finish.
    // If counter != nullptr: dispatches asynchronously and increments counter for each batch.
    template <typename Fn>
    void parallelFor(
        std::uint32_t itemCount,
        std::uint32_t minBatchSize,
        Fn&& rangeFn,
        JobCounter* counter = nullptr,
        JobPriority priority = JobPriority::High)
    {
        if (itemCount == 0u)
        {
            return;
        }

        const std::uint32_t safeMinBatch = std::max(1u, minBatchSize);
        if (itemCount <= safeMinBatch || m_workers.empty())
        {
            rangeFn(ParallelForRange{ .begin = 0u, .end = itemCount, .threadIndex = currentThreadIndex() });
            return;
        }

        const std::uint32_t totalThreads = workerCount() + 1u;
        const std::uint32_t targetBatches = totalThreads * 4u;
        const std::uint32_t batchSize = std::max(safeMinBatch, (itemCount + targetBatches - 1u) / targetBatches);

        JobCounter localCounter{};
        JobCounter* activeCounter = (counter != nullptr) ? counter : &localCounter;

        using DecayedFn = std::decay_t<Fn>;
        const DecayedFn fnCopy{ std::forward<Fn>(rangeFn) };

        for (std::uint32_t begin = 0; begin < itemCount; begin += batchSize)
        {
            const std::uint32_t end = std::min(begin + batchSize, itemCount);
            dispatch([fnCopy, begin, end](std::uint32_t threadIndex)
                {
                    fnCopy(ParallelForRange{ .begin = begin, .end = end, .threadIndex = threadIndex });
                }, activeCounter, priority);
        }

        if (counter == nullptr)
        {
            wait(localCounter);
        }
    }

    // Waits until counter.remaining() == 0 using work-helping (never steals Background by default).
    void wait(JobCounter& counter, bool allowBackground = false);
};

}
