#pragma once

// std
#include <atomic>
#include <cstdint>

// deps
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/SimulationContext.h>

namespace suffer::simulation {

struct ServerHostConfig
{
    double fixedDt{ 1.0 / 60.0 };
    std::uint64_t maxTicks{ 0 }; // 0 = run until requestStop()
    std::uint32_t maxCatchUpTicks{ 4 };
};

class ServerHost
{
private:
    ISimulation* m_simulation;
    std::atomic<bool> m_stopRequested{ false };

public:
    explicit ServerHost(ISimulation& simulation);
    ~ServerHost();
    ServerHost(const ServerHost&) = delete;
    ServerHost& operator=(const ServerHost&) = delete;
    ServerHost(ServerHost&&) = delete;
    ServerHost& operator=(ServerHost&&) = delete;

    [[nodiscard]] int run(SimulationContext& context, const ServerHostConfig& config = {});
    void requestStop() noexcept;
    [[nodiscard]] bool isStopRequested() const noexcept;
};

}
