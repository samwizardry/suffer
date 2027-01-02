#pragma once

// std
#include <algorithm>
#include <cstdint>

// deps
#include <suffer/core/Assert.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/client/RenderTime.h>

namespace suffer::client {

struct ClientLoopConfig
{
    double fixedDt{ 1.0 / 60.0 };
    double maxFrameDt{ 0.25 };
    std::uint32_t maxSubSteps{ 4 };
};

namespace detail {

class FixedTimestep
{
private:
    ClientLoopConfig m_config;
    double m_accumulator{ 0.0 };
    double m_totalRenderSeconds{ 0.0 };
    std::uint64_t m_tick{ 0 };

public:
    explicit FixedTimestep(const ClientLoopConfig& config = {})
        : m_config{ config }
    {
        SUFFER_ASSERT(config.fixedDt > 0.0 && config.maxSubSteps > 0);
    }

    ~FixedTimestep() = default;

    FixedTimestep(const FixedTimestep&) = delete;
    FixedTimestep& operator=(const FixedTimestep&) = delete;
    FixedTimestep(FixedTimestep&&) = delete;
    FixedTimestep& operator=(FixedTimestep&&) = delete;

    template<typename Fn>
    RenderTime advance(double rawFrameDt, Fn&& onFixedUpdate)
    {
        double clampedDt = std::clamp(rawFrameDt, 0.0, m_config.maxFrameDt);
        m_accumulator += clampedDt;
        m_totalRenderSeconds += clampedDt;

        std::uint32_t subSteps{ 0 };

        while (m_accumulator >= m_config.fixedDt && subSteps < m_config.maxSubSteps)
        {
            ++m_tick;

            const simulation::SimulationTime simTime{
                .tick{ m_tick },
                .fixedDt{ m_config.fixedDt },
                .totalSeconds{ static_cast<double>(m_tick) * m_config.fixedDt }
            };

            onFixedUpdate(simTime);
            m_accumulator -= m_config.fixedDt;
            ++subSteps;

            if (subSteps == m_config.maxSubSteps && m_accumulator >= m_config.fixedDt)
            {
                m_accumulator = 0.0;
            }
        }

        const float alpha = std::clamp(
            static_cast<float>(m_accumulator / m_config.fixedDt), 0.0f, 1.0f);

        return RenderTime{
            .frameDt{ clampedDt },
            .rawFrameDt{ rawFrameDt },
            .totalSeconds{ m_totalRenderSeconds },
            .interpolationAlpha{ alpha }
        };
    }
};

}

}
