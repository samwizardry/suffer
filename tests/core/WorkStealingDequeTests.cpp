// std
#include <atomic>
#include <cstddef>
#include <thread>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/threading/WorkStealingDeque.h>

using suffer::core::WorkStealingDeque;

TEST_CASE("WorkStealingDeque preserves LIFO for owner and FIFO for thieves", "[core][WorkStealingDeque]")
{
    WorkStealingDeque<int> deque{ 4 };
    CHECK(deque.capacity() == 4);
    CHECK(deque.emptyApprox());
    CHECK(deque.popBottom() == nullptr);
    CHECK(deque.stealTop() == nullptr);

    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;
    int e = 5;

    REQUIRE(deque.pushBottom(&a));
    REQUIRE(deque.pushBottom(&b));
    REQUIRE(deque.pushBottom(&c));
    REQUIRE(deque.pushBottom(&d));
    CHECK_FALSE(deque.pushBottom(&e));

    // Thief steals oldest (FIFO -> a)
    CHECK(deque.stealTop() == &a);
    // Owner pops newest (LIFO -> d)
    CHECK(deque.popBottom() == &d);
    // Thief steals next oldest (b)
    CHECK(deque.stealTop() == &b);
    // Last element popped by owner (c)
    CHECK(deque.popBottom() == &c);

    CHECK(deque.popBottom() == nullptr);
    CHECK(deque.stealTop() == nullptr);
}

TEST_CASE("WorkStealingDeque multithreaded stress test processes every item exactly once", "[core][WorkStealingDeque]")
{
    constexpr std::size_t totalItems = 200000;
    constexpr std::size_t thiefCount = 4;

    std::vector<std::atomic<int>> hitCount(totalItems);
    for (auto& c : hitCount)
    {
        c.store(0, std::memory_order_relaxed);
    }

    WorkStealingDeque<std::atomic<int>> deque{ 1024 };
    std::atomic<std::size_t> remaining{ totalItems };
    std::atomic<std::size_t> stolenCount{ 0 };

    std::vector<std::thread> thieves;
    thieves.reserve(thiefCount);

    for (std::size_t t = 0; t < thiefCount; ++t)
    {
        thieves.emplace_back([&]()
            {
                while (remaining.load(std::memory_order_acquire) > 0)
                {
                    if (std::atomic<int>* item = deque.stealTop())
                    {
                        item->fetch_add(1, std::memory_order_relaxed);
                        stolenCount.fetch_add(1, std::memory_order_relaxed);
                        remaining.fetch_sub(1, std::memory_order_release);
                    }
                    else
                    {
                        std::this_thread::yield();
                    }
                }
            });
    }

    // Owner pushes all items in small bursts and pops some itself
    std::size_t nextToPush = 0;
    while (nextToPush < totalItems)
    {
        for (int burst = 0; burst < 16 && nextToPush < totalItems; ++burst)
        {
            if (deque.pushBottom(&hitCount[nextToPush]))
            {
                ++nextToPush;
            }
            else
            {
                break;
            }
        }

        for (int pop = 0; pop < 4; ++pop)
        {
            if (std::atomic<int>* item = deque.popBottom())
            {
                item->fetch_add(1, std::memory_order_relaxed);
                remaining.fetch_sub(1, std::memory_order_release);
            }
            else
            {
                break;
            }
        }
    }

    // Owner helps drain whatever is left
    while (remaining.load(std::memory_order_acquire) > 0)
    {
        if (std::atomic<int>* item = deque.popBottom())
        {
            item->fetch_add(1, std::memory_order_relaxed);
            remaining.fetch_sub(1, std::memory_order_release);
        }
        else
        {
            std::this_thread::yield();
        }
    }

    for (auto& thief : thieves)
    {
        thief.join();
    }

    CHECK(stolenCount.load(std::memory_order_relaxed) > 0);
    for (std::size_t i = 0; i < totalItems; ++i)
    {
        REQUIRE(hitCount[i].load(std::memory_order_relaxed) == 1);
    }
}
