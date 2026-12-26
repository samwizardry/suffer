#pragma once

#include <cstdint>

namespace suffer::simulation {

class ISimulation
{
public:
    virtual ~ISimulation() = default;
    ISimulation(const ISimulation&) = delete;
    ISimulation& operator=(const ISimulation&) = delete;
    ISimulation(ISimulation&&) = delete;
    ISimulation& operator=(ISimulation&&) = delete;

    virtual void fixedUpdate(std::uint64_t tick, double fixedDt) = 0;

protected:
    ISimulation() = default;
};

} // namespace suffer::simulation
