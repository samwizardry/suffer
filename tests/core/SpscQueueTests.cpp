// std
#include <cstdint>
#include <thread>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/containers/SpscQueue.h>

using suffer::core::Scope;
using suffer::core::SpscQueue;

namespace {

struct TrackedItem
{
    inline static int alive{ 0 };

    int value{ 0 };

    explicit TrackedItem(int v) noexcept
        : value{ v }
    {
        ++alive;
    }

    TrackedItem(TrackedItem&& other) noexcept
        : value{ other.value }
    {
        other.value = -1;
        ++alive;
    }

    TrackedItem& operator=(TrackedItem&& other) noexcept
    {
        value = other.value;
        other.value = -1;
        return *this;
    }

    ~TrackedItem() noexcept
    {
        --alive;
    }

    TrackedItem(const TrackedItem&) = delete;
    TrackedItem& operator=(const TrackedItem&) = delete;
};

}

TEST_CASE("SpscQueue enforces FIFO, capacity bounds and wrap-around", "[core][SpscQueue]")
{
    SpscQueue<int> queue{ 4 };
    CHECK(queue.capacity() == 4);
    CHECK(queue.emptyApprox());
    CHECK_FALSE(queue.tryPop().has_value());

    REQUIRE(queue.tryPush(10));
    REQUIRE(queue.tryPush(20));
    REQUIRE(queue.tryPush(30));
    REQUIRE(queue.tryPush(40));
    CHECK_FALSE(queue.tryPush(50));

    int value = 0;
    REQUIRE(queue.tryPop(value));
    CHECK(value == 10);
    REQUIRE(queue.tryPop(value));
    CHECK(value == 20);

    // Wrap around
    REQUIRE(queue.tryPush(50));
    REQUIRE(queue.tryPush(60));
    CHECK_FALSE(queue.tryPush(70));

    for (const int expected : { 30, 40, 50, 60 })
    {
        CHECK(queue.tryPop() == expected);
    }

    CHECK_FALSE(queue.tryPop().has_value());
}

TEST_CASE("SpscQueue supports move-only types and destroys leftover items", "[core][SpscQueue]")
{
    TrackedItem::alive = 0;

    {
        SpscQueue<TrackedItem> queue{ 8 };
        REQUIRE(queue.tryEmplace(1));
        REQUIRE(queue.tryEmplace(2));
        REQUIRE(queue.tryEmplace(3));
        CHECK(TrackedItem::alive == 3);

        auto first = queue.tryPop();
        REQUIRE(first.has_value());
        if (first.has_value())
        {
            CHECK(first->value == 1);
        }
    }

    // Two unconsumed items must be cleanly destroyed by ~SpscQueue()
    CHECK(TrackedItem::alive == 0);

    SpscQueue<Scope<int>> scopes{ 4 };
    REQUIRE(scopes.tryPush(suffer::core::createScope<int>(77)));

    auto out = scopes.tryPop();
    REQUIRE(out.has_value());
    if (out.has_value())
    {
        CHECK(**out == 77);
    }
}

TEST_CASE("SpscQueue multithreaded stress test preserves strict order with zero loss", "[core][SpscQueue]")
{
    constexpr std::uint64_t totalItems = 1000000;
    SpscQueue<std::uint64_t> queue{ 256 };

    std::thread producer([&]()
        {
            for (std::uint64_t i = 0; i < totalItems; ++i)
            {
                while (!queue.tryPush(i))
                {
                    std::this_thread::yield();
                }
            }
        });

    std::uint64_t expected = 0;
    std::uint64_t value = 0;
    while (expected < totalItems)
    {
        if (queue.tryPop(value))
        {
            REQUIRE(value == expected);
            ++expected;
        }
        else
        {
            std::this_thread::yield();
        }
    }

    producer.join();
    CHECK(expected == totalItems);
    CHECK(queue.emptyApprox());
}
