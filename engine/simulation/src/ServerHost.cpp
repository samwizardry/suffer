// decl
#include <suffer/simulation/ServerHost.h>

// std
#include <atomic>
#include <cstdint>

// deps
#include <suffer/core/Assert.h>
#include <suffer/core/Log.h>
#include <suffer/core/Profile.h>
#include <suffer/core/os/OS.h>
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/SimulationTime.h>

// target
#include "Constants.h"

namespace suffer::simulation {

ServerHost::ServerHost(ISimulation& simulation)
    : m_simulation{ &simulation }
{
}

ServerHost::~ServerHost()
{
    m_simulation = nullptr;
}

int ServerHost::run(SimulationContext& context, const ServerHostConfig& config)
{
    SUFFER_PROFILE_THREAD("ServerSimThread");

    SUFFER_ASSERT(config.fixedDt > 0.0);
    if (config.fixedDt <= 0.0)
    {
        return 1;
    }

    m_stopRequested.store(false, std::memory_order_relaxed);

    if (!m_simulation->onInit(context))
    {
        return 1;
    }

    SUFFER_LOG_INFO(ServerHostLogCategory, "Server started (fixedDt={:.4f}s, maxTicks={}).",
        config.fixedDt, config.maxTicks);

    std::uint64_t tick{ 0 };
    double nextTickTime = core::os::nowSeconds();

    while (!m_stopRequested.load(std::memory_order_relaxed))
    {
        ++tick;
        const double tickStart = core::os::nowSeconds();
        const SimulationTime time
        {
            .tick{ tick },
            .fixedDt{ config.fixedDt },
            .totalSeconds{ static_cast<double>(tick) * config.fixedDt }
        };

        m_simulation->getWorld().getTime() = time;

        {
            SUFFER_PROFILE_ZONE_N("ServerHost::FixedUpdate");
            m_simulation->fixedUpdate(time);
        }

        const double tickDuration = core::os::nowSeconds() - tickStart;

        SUFFER_PROFILE_PLOT("Server/TickMs", tickDuration * 1000.0);

        if (tickDuration > config.fixedDt)
        {
            SUFFER_LOG_WARN(ServerHostLogCategory, "Server hitch on tick #{}: {:.2f} ms (budget {:.2f} ms)",
                tick, tickDuration * 1000.0, config.fixedDt * 1000.0);
        }

        if (config.maxTicks != 0 && tick >= config.maxTicks)
        {
            break;
        }

        if (m_stopRequested.load(std::memory_order_relaxed))
        {
            break;
        }

        nextTickTime += config.fixedDt;

        const double now = core::os::nowSeconds();
        const double maxLag = config.fixedDt * static_cast<double>(config.maxCatchUpTicks);
        if (now > nextTickTime + maxLag)
        {
            SUFFER_LOG_WARN(ServerHostLogCategory, "Dropping {:.1f} ms of accumulated server lag.",
                (now - nextTickTime) * 1000.0);
            nextTickTime = now;
        }
        else if (now < nextTickTime)
        {
            SUFFER_PROFILE_ZONE_N("ServerHost::SleepUntil");
            core::os::sleepUntil(nextTickTime);
        }

        SUFFER_PROFILE_FRAME_N("ServerTick");
    }

    m_simulation->onShutdown();

    SUFFER_LOG_INFO(ServerHostLogCategory, "Server stopped cleanly after {} ticks.", tick);
    return 0;
}

void ServerHost::requestStop() noexcept
{
    m_stopRequested.store(true, std::memory_order_relaxed);
}

bool ServerHost::isStopRequested() const noexcept
{
    return m_stopRequested.load(std::memory_order_relaxed);
}

}
