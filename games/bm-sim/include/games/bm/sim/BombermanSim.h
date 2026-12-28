#pragma once

// std
#include <cstdint>

// deps
#include <suffer/simulation/ISimulation.h>

namespace games::bm::sim {

class BombermanSim final : public suffer::simulation::ISimulation
{
public:
    BombermanSim() = default;
    ~BombermanSim() override = default;

    BombermanSim(const BombermanSim&) = delete;
    BombermanSim& operator=(const BombermanSim&) = delete;
    BombermanSim(BombermanSim&&) = delete;
    BombermanSim& operator=(BombermanSim&&) = delete;

    void fixedUpdate(std::uint64_t tick, double fixedDt) override;
};

}
