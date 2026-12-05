#pragma once

// c++ std
#include <cstdint>

// current target
#include "suffer/simulation/ISimulation.h"

namespace suffer::simulation {

class ServerHost {
public:
    explicit ServerHost(ISimulation& simulation);

    void Run(std::uint64_t maxTicks = 5, double fixedDt = 0.25);

private:
    ISimulation* m_Simulation;
};

}
