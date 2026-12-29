// std
#include <cstdint>
#include <thread>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/EventScope.h>

namespace {

struct TestEventA
{
    int value{ 0 };
};

struct TestEventB
{
    float value{ 0.0f };
};

struct SmallAlignedEvent
{
    std::uint8_t tag{ 0 };
};

struct LargeAlignedEvent
{
    std::uint64_t id{ 0 };
    double timestamp{ 0.0 };
};

struct Receiver
{
    int sum{ 0 };
    mutable int constCalls{ 0 };

    void onEventA(const TestEventA& event)
    {
        sum += event.value;
    }

    void onEventAConst(const TestEventA& event) const
    {
        constCalls += event.value;
    }
};

}

TEST_CASE("EventTypeIndex generates unique IDs across threads", "[core][EventBus]")
{
    suffer::core::EventTypeId idFromWorker = 0;
    std::thread worker([&]()
        {
            idFromWorker = suffer::core::EventTypeIndex::id<TestEventA>();
        });
    const auto idB = suffer::core::EventTypeIndex::id<TestEventB>();
    worker.join();

    REQUIRE(idFromWorker == suffer::core::EventTypeIndex::id<TestEventA>());
    REQUIRE(idFromWorker != idB);
}

TEST_CASE("EventBus synchronous trigger supports lambdas, member pointers and RAII scope", "[core][EventBus]")
{
    suffer::core::EventBus bus{};
    Receiver receiver{};
    int lambdaSum = 0;

    {
        suffer::core::EventScope scope{ bus };
        scope.subscribe([&](const TestEventA& e) { lambdaSum += e.value; });
        scope.subscribe(&receiver, &Receiver::onEventA);
        scope.subscribe(static_cast<const Receiver*>(&receiver), &Receiver::onEventAConst);

        bus.trigger(TestEventA{ .value = 10 });
        CHECK(lambdaSum == 10);
        CHECK(receiver.sum == 10);
        CHECK(receiver.constCalls == 10);
    }

    // After EventScope destruction no handlers should fire
    bus.trigger(TestEventA{ .value = 5 });
    CHECK(lambdaSum == 10);
    CHECK(receiver.sum == 10);
    CHECK(receiver.constCalls == 10);
}

TEST_CASE("EventBus enqueue/dispatch preserves FIFO order, alignment and double-buffering", "[core][EventBus]")
{
    suffer::core::EventBus bus{};
    suffer::core::EventScope scope{ bus };

    std::vector<std::uint64_t> order;

    scope.subscribe([&](const SmallAlignedEvent& e)
        {
            order.push_back(e.tag);
            // Enqueued during dispatch -> must fire only on the NEXT dispatch()
            if (e.tag == 1u)
            {
                bus.enqueue(SmallAlignedEvent{ .tag = 99u });
            }
        });

    scope.subscribe([&](const LargeAlignedEvent& e)
        {
            order.push_back(e.id);
            CHECK(e.timestamp == 12.5);
        });

    bus.enqueue(SmallAlignedEvent{ .tag = 1u });
    bus.enqueue(LargeAlignedEvent{ .id = 0x1122334455667788ull, .timestamp = 12.5 });
    bus.enqueue(SmallAlignedEvent{ .tag = 2u });

    CHECK(order.empty());

    bus.dispatch();
    REQUIRE(order.size() == 3);
    CHECK(order[0] == 1u);
    CHECK(order[1] == 0x1122334455667788ull);
    CHECK(order[2] == 2u);

    // Event enqueued inside dispatch fires on the second dispatch
    bus.dispatch();
    REQUIRE(order.size() == 4);
    CHECK(order[3] == 99u);

    // Empty dispatch is a no-op
    bus.dispatch();
    CHECK(order.size() == 4);
}

TEST_CASE("EventBus handles re-entrant subscribe, unsubscribe and nested triggers", "[core][EventBus]")
{
    suffer::core::EventBus bus{};
    suffer::core::EventScope mainScope{ bus };
    suffer::core::EventScope victimScope{ bus };
    suffer::core::EventScope dynamicScope{ bus };
    suffer::core::EventScope cancelledPendingScope{ bus };

    int victimCalls = 0;
    int dynamicCalls = 0;
    int cancelledPendingCalls = 0;
    int nestedBCalls = 0;

    mainScope.subscribe([&](const TestEventB&)
        {
            ++nestedBCalls;
        });

    mainScope.subscribe([&](const TestEventA& e)
        {
            // Unsubscribe another listener mid-trigger -> must not fire in this trigger
            victimScope.reset();

            // Subscribe a new listener mid-trigger -> must fire only on NEXT trigger
            if (e.value == 1)
            {
                dynamicScope.subscribe([&](const TestEventA&) { ++dynamicCalls; });

                // Subscribe and immediately cancel while still in pending queue
                cancelledPendingScope.subscribe([&](const TestEventA&) { ++cancelledPendingCalls; });
                cancelledPendingScope.reset();
            }

            // Nested trigger inside trigger
            bus.trigger(TestEventB{ .value = 3.0f });
        });

    victimScope.subscribe([&](const TestEventA&)
        {
            ++victimCalls;
        });

    bus.trigger(TestEventA{ .value = 1 });
    CHECK(victimCalls == 0);
    CHECK(dynamicCalls == 0);
    CHECK(cancelledPendingCalls == 0);
    CHECK(nestedBCalls == 1);

    // Now pending subscription is active, cancelled pending & victim are gone
    bus.trigger(TestEventA{ .value = 2 });
    CHECK(victimCalls == 0);
    CHECK(dynamicCalls == 1);
    CHECK(cancelledPendingCalls == 0);
    CHECK(nestedBCalls == 2);
}
