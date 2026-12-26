#pragma once

#include <suffer/client/ClientContext.h>
#include <suffer/simulation/World.h>

namespace games::bomberman {

class CameraController
{
private:
    static constexpr float SensitivityConstant = 0.022f;

    float m_moveSpeed{ 10.0f };
    float m_sensitivity{ 1.0f };

    float m_pitch{ 0.0f };
    float m_yaw{ 0.0f };

    suffer::simulation::Entity m_camera{ suffer::simulation::NullEntity };

public:
    explicit CameraController(suffer::simulation::Entity camera);

    void update(suffer::client::ClientContext& context, float deltaTime);
};

} // namespace games::bomberman
