#pragma once

namespace suffer::client {

struct RenderTime
{
    double frameDt{ 0.0 };
    double rawFrameDt{ 0.0 };
    double totalSeconds{ 0.0 };
    float interpolationAlpha{ 0.0f };

    [[nodiscard]] constexpr float frameDtF() const noexcept
    {
        return static_cast<float>(frameDt);
    }
};

}
