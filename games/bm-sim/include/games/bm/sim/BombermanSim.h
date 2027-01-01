#pragma once

// std
//#include <cstdint>

// deps
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/simulation/World.h>

namespace games::bm::sim {

class BombermanSim final : public suffer::simulation::ISimulation
{
private:
    suffer::simulation::World m_world{};

public:
    BombermanSim() = default;
    ~BombermanSim() override = default;

    BombermanSim(const BombermanSim&) = delete;
    BombermanSim& operator=(const BombermanSim&) = delete;
    BombermanSim(BombermanSim&&) = delete;
    BombermanSim& operator=(BombermanSim&&) = delete;

    [[nodiscard]] bool onInit(suffer::simulation::SimulationContext& context) override;
    void fixedUpdate(const suffer::simulation::SimulationTime& time) override;
    void onShutdown() override;

    [[nodiscard]] suffer::simulation::World& getWorld() noexcept override { return m_world; }
    [[nodiscard]] const suffer::simulation::World& getWorld() const noexcept override { return m_world; }
};

}
