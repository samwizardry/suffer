// std
#include <atomic>
#include <cstdint>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/threading/JobSystem.h>

using suffer::core::JobCounter;
using suffer::core::JobPriority;
using suffer::core::JobSystem;
using suffer::core::ParallelForRange;

TEST_CASE("JobSystem executes dispatched jobs and reports thread indices", "[core][JobSystem]")
{
    auto jobs = JobSystem::create({ .workerCount = 4 });
    REQUIRE(jobs != nullptr);
    CHECK(jobs->workerCount() == 4u);
    CHECK(jobs->currentThreadIndex() == 0u);

    constexpr std::uint32_t jobCount = 10000;
    std::atomic<std::uint32_t> completed{ 0 };
    std::atomic<bool> validIndices{ true };

    JobCounter counter{};
    for (std::uint32_t i = 0; i < jobCount; ++i)
    {
        jobs->dispatch([&](std::uint32_t threadIndex)
            {
                if (threadIndex > jobs->workerCount())
                {
                    validIndices.store(false, std::memory_order_relaxed);
                }
                completed.fetch_add(1, std::memory_order_relaxed);
            }, &counter, JobPriority::High);
    }

    jobs->wait(counter);
    CHECK(counter.isComplete());
    CHECK(completed.load(std::memory_order_acquire) == jobCount);
    CHECK(validIndices.load(std::memory_order_acquire));
}

TEST_CASE("JobSystem parallelFor handles large arrays and nested parallelFor without deadlocks", "[core][JobSystem]")
{
    auto jobs = JobSystem::create({ .workerCount = 4 });

    // Flat parallelFor
    constexpr std::uint32_t itemCount = 50000;
    std::vector<std::uint32_t> output(itemCount, 0u);

    jobs->parallelFor(itemCount, 256u, [&](const ParallelForRange& range)
        {
            for (std::uint32_t i = range.begin; i < range.end; ++i)
            {
                output[i] = i * 3u + 1u;
            }
        });

    for (std::uint32_t i = 0; i < itemCount; ++i)
    {
        REQUIRE(output[i] == i * 3u + 1u);
    }

    // Nested parallelFor + work-helping wait()
    constexpr std::uint32_t outerCount = 64;
    constexpr std::uint32_t innerCount = 256;
    std::atomic<std::uint64_t> nestedSum{ 0 };

    jobs->parallelFor(outerCount, 1u, [&](const ParallelForRange& outer)
        {
            for (std::uint32_t o = outer.begin; o < outer.end; ++o)
            {
                jobs->parallelFor(innerCount, 16u, [&](const ParallelForRange& inner)
                    {
                        std::uint64_t local = 0;
                        for (std::uint32_t k = inner.begin; k < inner.end; ++k)
                        {
                            local += 1u;
                        }
                        nestedSum.fetch_add(local, std::memory_order_relaxed);
                    });
            }
        });

    CHECK(nestedSum.load(std::memory_order_acquire) == static_cast<std::uint64_t>(outerCount) * innerCount);
}

TEST_CASE("JobSystem dispatchAfter enforces DAG dependency order and pooled counters", "[core][JobSystem]")
{
    auto jobs = JobSystem::create({ .workerCount = 4 });

    JobCounter* stageA = jobs->acquireCounter();
    JobCounter* stageB = jobs->acquireCounter();
    JobCounter* stageC = jobs->acquireCounter();

    std::atomic<int> phase{ 0 };
    std::atomic<bool> orderOk{ true };

    for (int i = 0; i < 64; ++i)
    {
        jobs->dispatch([&]()
            {
                phase.fetch_add(1, std::memory_order_relaxed);
            }, stageA, JobPriority::High);
    }

    jobs->dispatchAfter(*stageA, [&]()
        {
            if (phase.load(std::memory_order_acquire) != 64)
            {
                orderOk.store(false, std::memory_order_relaxed);
            }
            phase.store(100, std::memory_order_release);
        }, stageB, JobPriority::Normal);

    jobs->dispatchAfter(*stageB, [&]()
        {
            if (phase.load(std::memory_order_acquire) != 100)
            {
                orderOk.store(false, std::memory_order_relaxed);
            }
            phase.store(200, std::memory_order_release);
        }, stageC, JobPriority::Background);

    jobs->wait(*stageC);

    CHECK(orderOk.load(std::memory_order_acquire));
    CHECK(phase.load(std::memory_order_acquire) == 200);

    // dispatchAfter on an already-completed counter fires immediately
    JobCounter alreadyDone{};
    JobCounter followUp{};
    std::atomic<bool> fired{ false };
    jobs->dispatchAfter(alreadyDone, [&]()
        {
            fired.store(true, std::memory_order_release);
        }, &followUp);
    jobs->wait(followUp);
    CHECK(fired.load(std::memory_order_acquire));

    jobs->releaseCounter(stageA);
    jobs->releaseCounter(stageB);
    jobs->releaseCounter(stageC);
}
