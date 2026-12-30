// std
#include <cstdint>
#include <mutex>
#include <thread>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/threading/SpinLock.h>

using suffer::core::SpinLock;

TEST_CASE("SpinLock supports try_lock and std::scoped_lock", "[core][SpinLock]")
{
    SpinLock lock{};
    REQUIRE(lock.try_lock());
    CHECK_FALSE(lock.try_lock());
    lock.unlock();

    {
        const std::scoped_lock guard{ lock };
        CHECK_FALSE(lock.try_lock());
    }

    REQUIRE(lock.try_lock());
    lock.unlock();
}

TEST_CASE("SpinLock provides mutual exclusion under multithreaded contention", "[core][SpinLock]")
{
    constexpr int threadCount = 8;
    constexpr std::uint64_t iterationsPerThread = 50000;

    SpinLock lock{};
    std::uint64_t counter = 0;

    std::vector<std::thread> threads;
    threads.reserve(threadCount);

    for (int t = 0; t < threadCount; ++t)
    {
        threads.emplace_back([&]()
            {
                for (std::uint64_t i = 0; i < iterationsPerThread; ++i)
                {
                    const std::scoped_lock guard{ lock };
                    ++counter;
                }
            });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }

    CHECK(counter == static_cast<std::uint64_t>(threadCount) * iterationsPerThread);
}
