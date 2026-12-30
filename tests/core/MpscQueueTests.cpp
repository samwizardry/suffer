// std
#include <array>
#include <cstddef>
#include <cstdint>
#include <thread>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/containers/MpscQueue.h>

using suffer::core::MpscQueue;
using suffer::core::Scope;

namespace {

struct Packet
{
    std::uint32_t producerId{ 0 };
    std::uint32_t sequence{ 0 };
};

struct TrackedPayload
{
    inline static int alive{ 0 };

    int value{ 0 };

    explicit TrackedPayload(int v) noexcept
        : value{ v }
    {
        ++alive;
    }

    TrackedPayload(TrackedPayload&& other) noexcept
        : value{ other.value }
    {
        other.value = -1;
        ++alive;
    }

    TrackedPayload& operator=(TrackedPayload&& other) noexcept
    {
        value = other.value;
        other.value = -1;
        return *this;
    }

    ~TrackedPayload() noexcept
    {
        --alive;
    }

    TrackedPayload(const TrackedPayload&) = delete;
    TrackedPayload& operator=(const TrackedPayload&) = delete;
};

}

TEST_CASE("MpscQueue enforces capacity, FIFO and cleans up unconsumed items", "[core][MpscQueue]")
{
    MpscQueue<int> queue{ 4 };
    CHECK(queue.capacity() == 4);
    CHECK_FALSE(queue.tryPop().has_value());

    REQUIRE(queue.tryPush(1));
    REQUIRE(queue.tryPush(2));
    REQUIRE(queue.tryPush(3));
    REQUIRE(queue.tryPush(4));
    CHECK_FALSE(queue.tryPush(5));

    for (const int expected : { 1, 2, 3, 4 })
    {
        int value = 0;
        REQUIRE(queue.tryPop(value));
        CHECK(value == expected);
    }

    CHECK_FALSE(queue.tryPop().has_value());

    TrackedPayload::alive = 0;
    {
        MpscQueue<TrackedPayload> tracked{ 8 };
        REQUIRE(tracked.tryEmplace(10));
        REQUIRE(tracked.tryEmplace(20));
        REQUIRE(tracked.tryEmplace(30));
        CHECK(TrackedPayload::alive == 3);

        auto popped = tracked.tryPop();
        REQUIRE(popped.has_value());
        if (popped.has_value())
        {
            CHECK(popped->value == 10);
        }
    }
    CHECK(TrackedPayload::alive == 0);

    MpscQueue<Scope<int>> scopes{ 4 };
    REQUIRE(scopes.tryPush(suffer::core::createScope<int>(42)));

    auto scope = scopes.tryPop();
    REQUIRE(scope.has_value());
    if (scope.has_value())
    {
        CHECK(**scope == 42);
    }
}

TEST_CASE("MpscQueue multithreaded stress test delivers 1M messages without loss or reordering", "[core][MpscQueue]")
{
    constexpr std::size_t producerCount = 4;
    constexpr std::uint32_t itemsPerProducer = 250000;
    constexpr std::uint64_t totalExpected = static_cast<std::uint64_t>(producerCount) * itemsPerProducer;

    MpscQueue<Packet> queue{ 512 };
    std::vector<std::thread> producers;
    producers.reserve(producerCount);

    for (std::uint32_t p = 0; p < producerCount; ++p)
    {
        producers.emplace_back([&, p]()
            {
                for (std::uint32_t seq = 0; seq < itemsPerProducer; ++seq)
                {
                    while (!queue.tryEmplace(p, seq))
                    {
                        std::this_thread::yield();
                    }
                }
            });
    }

    std::array<std::uint32_t, producerCount> nextExpected{};
    std::uint64_t consumed = 0;
    Packet packet{};

    while (consumed < totalExpected)
    {
        if (queue.tryPop(packet))
        {
            REQUIRE(packet.producerId < producerCount);
            REQUIRE(packet.sequence == nextExpected[packet.producerId]);
            ++nextExpected[packet.producerId];
            ++consumed;
        }
        else
        {
            std::this_thread::yield();
        }
    }

    for (auto& producer : producers)
    {
        producer.join();
    }

    for (std::size_t p = 0; p < producerCount; ++p)
    {
        CHECK(nextExpected[p] == itemsPerProducer);
    }
    CHECK(queue.emptyApprox());
}
