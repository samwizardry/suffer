// std
#include <thread>

// deps
#include <catch2/catch_test_macros.hpp>

// sut
#include <suffer/core/events/EventBus.h>

namespace {

struct TestEventA { int value = 0; };
struct TestEventB { float value = 0.0f; };

} // namespace

TEST_CASE("EventTypeIndex generates unique IDs across threads", "[core][EventBus]")
{
    suffer::core::EventTypeId idFromWorker = 0;
    std::thread worker([&]() {
        idFromWorker = suffer::core::EventTypeIndex::id<TestEventA>();
        });
    const auto idB = suffer::core::EventTypeIndex::id<TestEventB>();
    worker.join();

    REQUIRE(idFromWorker == suffer::core::EventTypeIndex::id<TestEventA>());
    REQUIRE(idFromWorker != idB);
}
