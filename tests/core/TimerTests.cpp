// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Timer.h>
#include <suffer/core/os/OS.h>

TEST_CASE("Timer measures delta and total elapsed time", "[core][Timer]")
{
    suffer::core::Timer timer{};
    timer.start();

    CHECK(timer.delta() == 0.0);
    CHECK(timer.deltaF() == 0.0f);
    CHECK(timer.total() == 0.0);

    suffer::core::os::sleepUntil(suffer::core::os::nowSeconds() + 0.005);
    timer.tick();

    const double firstDelta = timer.delta();
    CHECK(firstDelta >= 0.003);
    CHECK(timer.deltaF() > 0.0f);
    CHECK(timer.total() >= firstDelta);

    suffer::core::os::sleepUntil(suffer::core::os::nowSeconds() + 0.005);
    timer.tick();

    CHECK(timer.total() > firstDelta);

    timer.start();
    CHECK(timer.delta() == 0.0);
    CHECK(timer.total() == 0.0);
}
