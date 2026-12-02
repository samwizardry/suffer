#pragma once

#include "suffer/simulation/ISimulation.h"

#include <cstdint>

namespace suffer::simulation {

class ServerHost {
public:
    explicit ServerHost(ISimulation& simulation);

    // maxTicks == 0 -> бесконечный цикл
    void Run(std::uint64_t maxTicks = 5, double fixedDt = 0.25);

private:
    ISimulation& m_Simulation;
};

} // namespace suffer::simulation
