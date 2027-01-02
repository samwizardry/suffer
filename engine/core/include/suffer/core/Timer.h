#pragma once

// std
#include <algorithm>

// deps
#include <suffer/core/os/OS.h>

namespace suffer::core {

class Timer
{
private:
    double m_startTime{};
    double m_lastTime{};

    double m_elapsedSinceLastTick{};
    double m_elapsedTotal{};

public:
    void start() noexcept
    {
        m_startTime = os::nowSeconds();
        m_lastTime = m_startTime;
        m_elapsedSinceLastTick = 0;
        m_elapsedTotal = 0;
    }

    void tick() noexcept
    {
        const double now = os::nowSeconds();

        m_elapsedSinceLastTick = std::max(0.0, now - m_lastTime);
        m_elapsedTotal = std::max(0.0, now - m_startTime);

        m_lastTime = now;
    }

    // Seconds elapsed since last tick.
    [[nodiscard]] double delta() const noexcept { return m_elapsedSinceLastTick; }

    // Seconds elapsed since last tick.
    [[nodiscard]] float deltaF() const noexcept { return static_cast<float>(m_elapsedSinceLastTick); }

    // Total seconds elapsed since start.
    [[nodiscard]] double total() const noexcept { return m_elapsedTotal; }
};

}
