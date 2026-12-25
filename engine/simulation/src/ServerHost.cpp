module;

#include <suffer/core/LogMacros.h>

module suffer.simulation.serverhost;

import std;

import suffer.core.log;

import suffer.simulation.constants;

namespace suffer::simulation {

ServerHost::ServerHost(ISimulation& simulation)
    : m_simulation{ &simulation }
{
}

ServerHost::~ServerHost()
{
    m_simulation = nullptr;
}

void ServerHost::run(std::uint64_t maxTicks, double fixedDt)
{
    SUFFER_LOG_INFO(SimulationLogCategory, "ServerHost started (headless simulation loop).");

    const auto sleepDuration = std::chrono::duration<double>(fixedDt);
    for (std::uint64_t tick = 1; maxTicks == 0 || tick <= maxTicks; ++tick) {
        m_simulation->fixedUpdate(tick, fixedDt);
        std::this_thread::sleep_for(sleepDuration);
    }

    SUFFER_LOG_INFO(SimulationLogCategory, "ServerHost stopped cleanly.");
}

}
