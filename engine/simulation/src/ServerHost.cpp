#include "suffer/simulation/ServerHost.h"

#include "suffer/core/Log.h"

#include <chrono>
#include <thread>

namespace suffer::simulation {

ServerHost::ServerHost(ISimulation& simulation)
    : m_Simulation(simulation)
{
}

void ServerHost::Run(std::uint64_t maxTicks, double fixedDt)
{
    SUFFER_LOG_INFO("ServerHost started (headless simulation loop).");

    const auto sleepDuration = std::chrono::duration<double>(fixedDt);
    for (std::uint64_t tick = 1; maxTicks == 0 || tick <= maxTicks; ++tick) {
        m_Simulation.FixedUpdate(tick, fixedDt);
        std::this_thread::sleep_for(sleepDuration);
    }

    SUFFER_LOG_INFO("ServerHost stopped cleanly.");
}

} // namespace suffer::simulation
