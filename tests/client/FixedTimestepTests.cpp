// std
#include <cstdint>
#include <vector>

// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <suffer/client/FixedTimestep.h>
#include <suffer/client/RenderTime.h>
#include <suffer/simulation/SimulationTime.h>

TEST_CASE("FixedTimestep advances deterministically at 60 Hz, 144 Hz and 30 Hz", "[client][FixedTimestep]")
{
    using Catch::Approx;
    using suffer::client::ClientLoopConfig;
    using suffer::client::RenderTime;
    using suffer::client::detail::FixedTimestep;
    using suffer::simulation::SimulationTime;

    constexpr double fixedDt = 1.0 / 60.0;
    const ClientLoopConfig cfg{
        .fixedDt = fixedDt,
        .maxFrameDt = 0.25,
        .maxSubSteps = 4u
    };

    SECTION("Exact 60 Hz executes 1 step per frame with zero alpha")
    {
        FixedTimestep stepper{ cfg };
        std::vector<SimulationTime> ticks;

        for (int frame = 0; frame < 3; ++frame)
        {
            const RenderTime rt = stepper.advance(fixedDt, [&](const SimulationTime& t)
                {
                    ticks.push_back(t);
                });

            CHECK(rt.frameDt == Approx(fixedDt));
            CHECK(rt.rawFrameDt == Approx(fixedDt));
            CHECK(rt.interpolationAlpha == Approx(0.0f).margin(1e-5f));
        }

        REQUIRE(ticks.size() == 3u);
        for (std::uint64_t i = 0; i < 3; ++i)
        {
            CHECK(ticks[i].tick == i + 1);
            CHECK(ticks[i].fixedDt == Approx(fixedDt));
            CHECK(ticks[i].totalSeconds == Approx(static_cast<double>(i + 1) * fixedDt));
        }
    }

    SECTION("144 Hz accumulates fractional frames into smooth alpha")
    {
        FixedTimestep stepper{ cfg };
        constexpr double dt144 = 1.0 / 144.0;
        std::uint32_t steps = 0;

        const RenderTime rt1 = stepper.advance(dt144, [&](const SimulationTime&) { ++steps; });
        CHECK(steps == 0u);
        CHECK(rt1.interpolationAlpha == Approx(5.0f / 12.0f).margin(1e-5f));

        const RenderTime rt2 = stepper.advance(dt144, [&](const SimulationTime&) { ++steps; });
        CHECK(steps == 0u);
        CHECK(rt2.interpolationAlpha == Approx(10.0f / 12.0f).margin(1e-5f));

        const RenderTime rt3 = stepper.advance(dt144, [&](const SimulationTime&) { ++steps; });
        CHECK(steps == 1u);
        CHECK(rt3.interpolationAlpha == Approx(3.0f / 12.0f).margin(1e-5f));
    }

    SECTION("30 Hz executes 2 fixed steps per render frame")
    {
        FixedTimestep stepper{ cfg };
        std::vector<std::uint64_t> ticks;

        const RenderTime rt = stepper.advance(1.0 / 30.0, [&](const SimulationTime& t)
            {
                ticks.push_back(t.tick);
            });

        REQUIRE(ticks.size() == 2u);
        CHECK(ticks[0] == 1u);
        CHECK(ticks[1] == 2u);
        CHECK(rt.interpolationAlpha == Approx(0.0f).margin(1e-5f));
    }
}

TEST_CASE("FixedTimestep clamps large dt and prevents spiral of death", "[client][FixedTimestep]")
{
    using Catch::Approx;
    using suffer::client::ClientLoopConfig;
    using suffer::client::RenderTime;
    using suffer::client::detail::FixedTimestep;
    using suffer::simulation::SimulationTime;

    const ClientLoopConfig cfg{
        .fixedDt = 1.0 / 60.0,
        .maxFrameDt = 0.25,
        .maxSubSteps = 4u
    };

    FixedTimestep stepper{ cfg };
    std::uint32_t steps = 0;

    // Simulate debugger pause (5 seconds)
    const RenderTime rt = stepper.advance(5.0, [&](const SimulationTime&) { ++steps; });

    CHECK(rt.rawFrameDt == Approx(5.0));
    CHECK(rt.frameDt == Approx(0.25));
    CHECK(rt.totalSeconds == Approx(0.25));
    CHECK(steps == 4u);
    CHECK(rt.interpolationAlpha == Approx(0.0f).margin(1e-6f));

    // Negative dt is safely clamped to 0
    steps = 0;
    const RenderTime rtNeg = stepper.advance(-1.0, [&](const SimulationTime&) { ++steps; });
    CHECK(steps == 0u);
    CHECK(rtNeg.frameDt == Approx(0.0));
    CHECK(rtNeg.interpolationAlpha == Approx(0.0f).margin(1e-6f));
}
