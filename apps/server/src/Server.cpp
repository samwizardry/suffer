#include "suffer/core/Log.h"
#include "suffer/simulation/ISimulation.h"
#include "suffer/simulation/ServerHost.h"

#include <string>

namespace {

class DummySimulation final : public suffer::simulation::ISimulation {
public:
    void FixedUpdate(std::uint64_t tick, double fixedDt) override
    {
        SUFFER_LOG_INFO("Server tick #{} (dt={})", tick, fixedDt);
    }
};

} // namespace

int main()
{
    suffer::core::LogConfig logConfig{};
    logConfig.AppName = "server";
    logConfig.FlushOnLevel = suffer::core::LogLevel::Info;
    suffer::core::Log::Init(logConfig);

    SUFFER_LOG_INFO("Starting suffer server...");
    DummySimulation sim;
    suffer::simulation::ServerHost host(sim);
    host.Run(5, 0.25);

    suffer::core::Log::Shutdown();

    return 0;
}
