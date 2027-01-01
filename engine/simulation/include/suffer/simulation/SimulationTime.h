#pragma once

// std
#include <cstdint>

namespace suffer::simulation {

struct SimulationTime
{
    std::uint64_t tick{ 0 };
    double fixedDt{ 1.0 / 60.0 };
    double totalSeconds{ 0.0 };

    [[nodiscard]] constexpr float fixedDtF() const noexcept
    {
        return static_cast<float>(fixedDt);
    }
};

}
