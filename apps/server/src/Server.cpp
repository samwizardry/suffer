// std
#include <cstdint>

// deps
#include <suffer/core/Log.h>
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/ServerHost.h>

namespace {

inline constexpr suffer::core::LogCategory ServerLogCategory{ .name = "Server" };

class DummySimulation final : public suffer::simulation::ISimulation {
public:
    void fixedUpdate(std::uint64_t tick, double fixedDt) override
    {
        SUFFER_LOG_INFO(ServerLogCategory, "Server tick #{} (dt={})", tick, fixedDt);
    }
};

}

int main()
{
    suffer::core::Log::init();

    //SUFFER_LOG_INFO(RuntimeLogCategory, "Initializing server...");

    DummySimulation sim;

    suffer::simulation::ServerHost host(sim);
    suffer::simulation::ServerHostConfig cfg{
        .fixedDt = 0.25f,
        .maxTicks = 5,
        .maxCatchUpTicks = 4
    };

    host.run(cfg);

    suffer::core::Log::shutdown();

    return 0;
}
