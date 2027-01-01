#pragma once

// std
//#include <cstdint>

// deps
#include <suffer/simulation/World.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/SimulationTime.h>

namespace suffer::simulation {

class ISimulation
{
public:
    virtual ~ISimulation() = default;
    ISimulation(const ISimulation&) = delete;
    ISimulation& operator=(const ISimulation&) = delete;
    ISimulation(ISimulation&&) = delete;
    ISimulation& operator=(ISimulation&&) = delete;

    [[nodiscard]] virtual bool onInit(SimulationContext& context) = 0;
    virtual void fixedUpdate(const SimulationTime& time) = 0;
    virtual void onShutdown() = 0;

    [[nodiscard]] virtual World& getWorld() noexcept = 0;
    [[nodiscard]] virtual const World& getWorld() const noexcept = 0;

protected:
    ISimulation() = default;
};

}
