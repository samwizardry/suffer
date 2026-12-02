#pragma once

#include <cstdint>

namespace suffer::simulation {

class ISimulation {
public:
    virtual ~ISimulation() = default;
    virtual void FixedUpdate(std::uint64_t tick, double fixedDt) = 0;
};

} // namespace suffer::simulation
