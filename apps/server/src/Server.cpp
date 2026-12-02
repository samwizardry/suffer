#include "suffer/core/Log.h"
#include "suffer/simulation/ISimulation.h"
#include "suffer/simulation/ServerHost.h"

#include <string>

namespace {

class DummySimulation final : public suffer::simulation::ISimulation {
public:
    void FixedUpdate(std::uint64_t tick, double fixedDt) override
    {
        suffer::core::Log::Info(
            "Server tick #" + std::to_string(tick) +
            " (dt=" + std::to_string(fixedDt) + ")");
    }
};

} // namespace

int main()
{
    suffer::core::Log::Info("Starting suffer server...");
    DummySimulation sim;
    suffer::simulation::ServerHost host(sim);
    host.Run(5, 0.25);
    return 0;
}
