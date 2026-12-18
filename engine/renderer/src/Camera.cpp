// decl
#include "suffer/renderer/Camera.h"

// std
#include <algorithm>

// deps
#include <suffer/core/Math.h>
#include <suffer/platform/Input.h>

namespace suffer::renderer {

Camera::Camera(ProjectionType type, float viewWidth, float viewHeight, float fovY, float orthoSize, float nearZ, float farZ)
    : m_type{ type }
    , m_viewWidth{ viewWidth }
    , m_viewHeight{ viewHeight }
    , m_fovY{ fovY }
    , m_orthoSize{ orthoSize }
    , m_nearZ{ nearZ }
    , m_farZ{ farZ }
{
    const math::mat rotation = math::rotationRollPitchYaw(math::toRadians(m_pitch), math::toRadians(m_yaw), 0.0f);
    const math::vec forward = math::normalize3(math::vec3TransformNormal(math::load(math::Forward), rotation));
    const math::vec up = math::normalize3(math::vec3TransformNormal(math::load(math::Up), rotation));
    math::store(m_view, math::lookTo(math::load(m_position), forward, up));

    calculateProjection();
}

void Camera::update(float dt, const platform::KeyboardState& keyboard, const platform::MouseState& mouse)
{
    if (mouse.relativeModeEnabled)
    {
        const float sens = SensitivityConstant * m_sensitivity;
        m_yaw -= mouse.deltaX * sens;
        m_pitch -= mouse.deltaY * sens;
        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    }

    const math::mat rotation = math::rotationRollPitchYaw(math::toRadians(m_pitch), math::toRadians(m_yaw), 0.0f);

    const math::vec forward = math::normalize3(math::vec3TransformNormal(math::load(math::Forward), rotation));
    const math::vec right = math::normalize3(math::vec3TransformNormal(math::load(math::Right), rotation));
    const math::vec up = math::normalize3(math::vec3TransformNormal(math::load(math::Up), rotation));

    float moveForward = 0.0f;
    float moveRight = 0.0f;

    if (keyboard.isDown(platform::Scancode::SCANCODE_W))
    {
        moveForward += 1.0f;
    }
    if (keyboard.isDown(platform::Scancode::SCANCODE_S))
    {
        moveForward -= 1.0f;
    }
    if (keyboard.isDown(platform::Scancode::SCANCODE_A))
    {
        moveRight -= 1.0f;
    }
    if (keyboard.isDown(platform::Scancode::SCANCODE_D))
    {
        moveRight += 1.0f;
    }

    math::vec position = math::load(m_position);

    if (moveForward != 0.0f || moveRight != 0.0f)
    {
        const math::vec moveDir = math::normalize3(math::add(math::scale(forward, moveForward), math::scale(right, moveRight)));
        position = math::add(position, math::scale(moveDir, m_moveSpeed * dt));
        math::store(m_position, position);
    }

    const math::mat view = math::lookTo(position, forward, up);
    math::store(m_view, view);

    math::store(m_viewProj, view * math::load(m_proj));
}

void Camera::setProjectionType(ProjectionType type) noexcept
{
    m_type = type;
    calculateProjection();
}

void Camera::setViewWidth(float viewWidth) noexcept
{
    m_viewWidth = viewWidth;
    calculateProjection();
}

void Camera::setViewHeight(float viewHeight) noexcept
{
    m_viewHeight = viewHeight;
    calculateProjection();
}

void Camera::setFovY(float fovY) noexcept
{
    m_fovY = fovY;
    calculateProjection();
}

void Camera::setViewportSize(float viewWidth, float viewHeight) noexcept
{
    m_viewWidth = viewWidth;
    m_viewHeight = viewHeight;
    calculateProjection();
}

void Camera::setOrthoSize(float orthoSize) noexcept
{
    m_orthoSize = orthoSize;
    calculateProjection();
}

void Camera::setNearZ(float nearZ) noexcept
{
    m_nearZ = nearZ;
    calculateProjection();
}

void Camera::setFarZ(float farZ) noexcept
{
    m_farZ = farZ;
    calculateProjection();
}

void Camera::setNearZFarZ(float nearZ, float farZ) noexcept
{
    m_nearZ = nearZ;
    m_farZ = farZ;
    calculateProjection();
}

void Camera::calculateProjection() noexcept
{
    const float aspectRatio = m_viewWidth / m_viewHeight;

    math::mat proj{};

    switch (m_type)
    {
    case ProjectionType::Orthographic:
        proj = math::orthographicReversedZ(m_orthoSize * aspectRatio, m_orthoSize, m_nearZ, m_farZ);
        break;
    case ProjectionType::Perspective:
        proj = math::perspectiveReversedZ(math::toRadians(m_fovY), aspectRatio, m_nearZ, m_farZ);
        break;
    }

    math::store(m_proj, proj);
    math::store(m_viewProj, math::load(m_view) * math::load(m_proj));
}

}
