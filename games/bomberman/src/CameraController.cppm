module;

#include <DirectXMath.h>
#include <entt/entt.hpp>

export module games.bomberman.cameracontroller;

import suffer.math;
import suffer.mathconvert;
import suffer.mathmatrix;
import suffer.mathmisc;
import suffer.mathvector;

import suffer.simulation.components;

import suffer.platform;
import suffer.platform.input;

import suffer.client.clientcontext;

export namespace games::bomberman {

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

CameraController::CameraController(suffer::simulation::Entity camera)
    : m_camera{ camera }
{
}

void CameraController::update(suffer::client::ClientContext& context, float deltaTime)
{
    auto& registry = context.world.getRegistry();
    if (!registry.valid(m_camera))
    {
        return;
    }

    const auto& keyboard = context.platform.getKeyboard();
    const auto& mouse = context.platform.getMouse();

    auto& transform = registry.get<suffer::simulation::TransformComponent>(m_camera);
    suffer::math::vec rotation = suffer::math::loadFloat4(&transform.rotation);

    if (mouse.relativeModeEnabled)
    {
        const float sens = SensitivityConstant * m_sensitivity;

        m_pitch -= mouse.deltaY * sens;
        m_yaw -= mouse.deltaX * sens;

        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);

        const float pitch = suffer::math::toRadians(m_pitch);
        const float yaw = suffer::math::toRadians(m_yaw);

        rotation = suffer::math::quatRotationRollPitchYaw(pitch, yaw, 0.0f);
        suffer::math::storeFloat4(&transform.rotation, rotation);
    }

    const auto rotationMat = suffer::math::matRotationQuaternion(rotation);

    const suffer::math::vec forward = suffer::math::vec3Normalize(suffer::math::vec3TransformNormal(suffer::math::Forward, rotationMat));
    const suffer::math::vec right = suffer::math::vec3Normalize(suffer::math::vec3TransformNormal(suffer::math::Right, rotationMat));

    float moveForward = 0.0f;
    float moveRight = 0.0f;

    if (keyboard.isDown(suffer::platform::Scancode::SCANCODE_W))
    {
        moveForward += 1.0f;
    }
    if (keyboard.isDown(suffer::platform::Scancode::SCANCODE_S))
    {
        moveForward -= 1.0f;
    }
    if (keyboard.isDown(suffer::platform::Scancode::SCANCODE_A))
    {
        moveRight -= 1.0f;
    }
    if (keyboard.isDown(suffer::platform::Scancode::SCANCODE_D))
    {
        moveRight += 1.0f;
    }

    if (moveForward != 0.0f || moveRight != 0.0f)
    {
        auto position = suffer::math::loadFloat3(&transform.position);
        const auto moveDir = suffer::math::vec3Normalize(suffer::math::vecAdd(suffer::math::vecScale(forward, moveForward), suffer::math::vecScale(right, moveRight)));
        position = suffer::math::vecAdd(position, suffer::math::vecScale(moveDir, m_moveSpeed * deltaTime));
        suffer::math::storeFloat3(&transform.position, position);
    }
}

}
