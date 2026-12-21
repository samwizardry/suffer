#pragma once

// std
#include <chrono>
#include <algorithm>

namespace suffer::core {

using clock = std::chrono::steady_clock;

class Timer
{
private:
    clock::time_point m_lastTime;

    double m_elapsedSinceLastTick{}; // seconds
    double m_elapsedTotal{}; // seconds

public:
    void start() noexcept
    {
        m_lastTime = clock::now();
    }

    void tick() noexcept
    {
        const clock::time_point now = clock::now();

        m_elapsedSinceLastTick = std::chrono::duration<double>{ now - m_lastTime }.count();
        m_elapsedTotal += m_elapsedSinceLastTick;

        m_lastTime = now;
    }

    // Seconds elapsed since last tick.
    [[nodiscard]] double delta() const noexcept { return m_elapsedSinceLastTick; }
    // Total seconds elapsed since start.
    [[nodiscard]] double total() const noexcept { return m_elapsedTotal; }
};

}
