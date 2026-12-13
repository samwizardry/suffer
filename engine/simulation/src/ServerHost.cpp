// declt
#include "suffer/simulation/ServerHost.h"

// std
#include <chrono>
#include <thread>
#include <cstdint>

// deps
#include <suffer/core/Log.h>

// target
#include "suffer/simulation/ISimulation.h"
#include "Constants.h"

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
