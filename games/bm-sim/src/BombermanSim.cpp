// decl
#include <games/bm/sim/BombermanSim.h>

// std
#include <cstdint>

// deps
#include <suffer/core/Log.h>

// target
#include "Constants.h"

namespace games::bm::sim {

void BombermanSim::fixedUpdate(std::uint64_t tick, double fixedDt)
{
    SUFFER_LOG_INFO(BombermanSimLogCategory, "BombermanSim tick #{} (dt={:.4f}s)", tick, fixedDt);
}

}
