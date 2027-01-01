// std
#include <array>
#include <cstdint>
#include <string_view>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/CommandLineArgs.h>
#include <suffer/core/Log.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/ServerHost.h>

#ifdef SUFFER_GAME_BOMBERMAN
#include <games/bm/sim/BombermanSim.h>
#else
#error "No SUFFER_GAME_* macro defined!"
#endif

namespace {

inline constexpr suffer::core::LogCategory ServerLogCategory{ .name = "Server" };

struct LaunchArgs
{
    std::uint64_t tickrate{ 60 };
    std::uint64_t maxTicks{ 0 };
};

LaunchArgs parseArgs(int argc, char** argv)
{
    const auto cli = suffer::core::CommandLineArgs::parse(argc, argv);

    constexpr std::array<std::string_view, 2> knownOptions{ "tickrate", "max-ticks" };
    for (const std::string_view unknown : cli.getUnknownOptions(knownOptions))
    {
        SUFFER_LOG_WARN(ServerLogCategory, "Unknown CLI argument: '--{}'", unknown);
    }

    LaunchArgs args{};
    if (const auto tickrate = cli.getUInt("tickrate"))
    {
        if (*tickrate > 0u)
        {
            args.tickrate = *tickrate;
        }
        else
        {
            SUFFER_LOG_WARN(ServerLogCategory, "Invalid --tickrate=0, using default ({}).", args.tickrate);
        }
    }

    if (const auto maxTicks = cli.getUInt("max-ticks"))
    {
        args.maxTicks = *maxTicks;
    }

    return args;
}

suffer::core::Scope<suffer::simulation::ISimulation> createSimulation()
{
#ifdef SUFFER_GAME_BOMBERMAN
    return suffer::core::createScope<games::bm::sim::BombermanSim>();
#else
    return nullptr;
#endif
}

}

int main(int argc, char** argv)
{
    const suffer::core::LogGuard logGuard
    {
        suffer::core::LogConfig
        {
            .appName = "server",
            .flushOnLevel = suffer::core::LogLevel::Info
        }
    };

    LaunchArgs launchArgs{ parseArgs(argc, argv) };

    SUFFER_LOG_INFO(ServerLogCategory, "Starting suffer dedicated server...");

    SUFFER_LOG_INFO(ServerLogCategory, "Creating event bus.");
    suffer::core::Scope<suffer::core::EventBus> eventBus = suffer::core::createScope<suffer::core::EventBus>();
    SUFFER_LOG_INFO(ServerLogCategory, "Event bus created.");

    SUFFER_LOG_INFO(ServerLogCategory, "Creating job system.");
    suffer::core::Scope<suffer::core::JobSystem> jobs = suffer::core::JobSystem::create();
    SUFFER_LOG_INFO(ServerLogCategory, "Job system created.");

    suffer::simulation::SimulationContext simContext{
        .eventBus{ *eventBus },
        .jobs{ *jobs }
    };

    SUFFER_LOG_INFO(ServerLogCategory, "Creating simulation.");
    suffer::core::Scope<suffer::simulation::ISimulation> simulation{ createSimulation() };
    if (!simulation)
    {
        SUFFER_LOG_FATAL(ServerLogCategory, "Failed to create a simulation!");
        return 1;
    }

    suffer::core::Scope<suffer::simulation::ServerHost> host = suffer::core::createScope<suffer::simulation::ServerHost>(*simulation);
    const int result = host->run(simContext, { .fixedDt = 1.0 / static_cast<double>(launchArgs.tickrate), .maxTicks = launchArgs.maxTicks });

    if (result == 0)
    {
        SUFFER_LOG_INFO(ServerLogCategory, "Server exited cleanly.");
    }
    else
    {
        SUFFER_LOG_FATAL(ServerLogCategory, "Something went wrong while running!");
    }

    host.reset();
    simulation.reset();
    jobs.reset();
    eventBus.reset();

    return result;
}
