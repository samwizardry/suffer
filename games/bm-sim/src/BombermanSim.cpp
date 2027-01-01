// decl
#include <games/bm/sim/BombermanSim.h>

// std
//#include <cstdint>

// deps
#include <suffer/core/Log.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/simulation/World.h>

// target
#include "Constants.h"

namespace games::bm::sim {

bool BombermanSim::onInit(suffer::simulation::SimulationContext& context)
{
    return true;
}

void BombermanSim::fixedUpdate(const suffer::simulation::SimulationTime& time)
{
    SUFFER_LOG_INFO(BombermanSimLogCategory, "BombermanSim tick #{} (dt={:.4f}s)", time.tick, time.fixedDtF());

    m_world.flushDestroyed();
}

void BombermanSim::onShutdown()
{

}

}
