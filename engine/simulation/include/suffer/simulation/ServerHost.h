#pragma once

// std
#include <cstdint>

// target
#include "suffer/simulation/ISimulation.h"

namespace suffer::simulation {

class ServerHost {
private:
    ISimulation* m_simulation;

public:
    explicit ServerHost(ISimulation& simulation);

    void run(std::uint64_t maxTicks = 5, double fixedDt = 0.25);
};

}
