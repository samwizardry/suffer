// deps
#include <suffer/core/Log.h>
#include <suffer/simulation/ServerHost.h>

#ifdef SUFFER_GAME_BOMBERMAN
#include <games/bm/sim/BombermanSim.h>
#else
#error "No SUFFER_GAME_* macro defined!"
#endif

namespace {

inline constexpr suffer::core::LogCategory ServerLogCategory{ .name = "Server" };

struct LogGuard
{
    explicit LogGuard(const suffer::core::LogConfig& config = {})
    {
        suffer::core::Log::init(config);
    }

    ~LogGuard()
    {
        suffer::core::Log::shutdown();
    }

    LogGuard(const LogGuard&) = delete;
    LogGuard& operator=(const LogGuard&) = delete;
    LogGuard(LogGuard&&) = delete;
    LogGuard& operator=(LogGuard&&) = delete;
};

}

int main()
{
    const LogGuard logGuard{
           {
               .appName = "server",
               .flushOnLevel = suffer::core::LogLevel::Info
           }
    };

    SUFFER_LOG_INFO(ServerLogCategory, "Starting suffer dedicated server...");

#ifdef SUFFER_GAME_BOMBERMAN
    games::bm::sim::BombermanSim simulation{};
#endif

    suffer::simulation::ServerHost host{ simulation };
    host.run({ .fixedDt = 1.0 / 60.0, .maxTicks = 60 });

    SUFFER_LOG_INFO(ServerLogCategory, "Server exited cleanly.");

    return 0;
}
