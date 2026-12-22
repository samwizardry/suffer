// decl
#include "suffer/renderer/Camera.h"

// std
#include <algorithm>

// deps
#include <suffer/core/Assert.h>
#include <suffer/core/Math.h>
#include <suffer/core/MathConvert.h>
#include <suffer/core/MathVector.h>
#include <suffer/core/MathMatrix.h>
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
    const math::mat rotation = math::matRotationRollPitchYaw(math::toRadians(m_pitch), math::toRadians(m_yaw), 0.0f);
    const math::vec forward = math::vec3Normalize(math::vec3TransformNormal(math::Forward, rotation));
    const math::vec up = math::vec3Normalize(math::vec3TransformNormal(math::Up, rotation));
    math::storeFloat4x4(&m_view, math::matLookToRH(math::loadFloat3(&m_position), forward, up));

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

    const math::mat rotation = math::matRotationRollPitchYaw(math::toRadians(m_pitch), math::toRadians(m_yaw), 0.0f);

    const math::vec forward = math::vec3Normalize(math::vec3TransformNormal(math::Forward, rotation));
    const math::vec right = math::vec3Normalize(math::vec3TransformNormal(math::Right, rotation));
    const math::vec up = math::vec3Normalize(math::vec3TransformNormal(math::Up, rotation));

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

    math::vec position = math::loadFloat3(&m_position);

    if (moveForward != 0.0f || moveRight != 0.0f)
    {
        const math::vec moveDir = math::vec3Normalize(math::vecAdd(math::vecScale(forward, moveForward), math::vecScale(right, moveRight)));
        position = math::vecAdd(position, math::vecScale(moveDir, m_moveSpeed * dt));
        math::storeFloat3(&m_position, position);
    }

    const math::mat view = math::matLookToRH(position, forward, up);
    math::storeFloat4x4(&m_view, view);

    math::storeFloat4x4(&m_viewProj, view * math::loadFloat4x4(&m_proj));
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
        proj = math::matOrthographicReversedZRH(m_orthoSize * aspectRatio, m_orthoSize, m_nearZ, m_farZ);
        break;
    case ProjectionType::Perspective:
        proj = math::matPerspectiveReversedZForRH(math::toRadians(m_fovY), aspectRatio, m_nearZ, m_farZ);
        break;
    default: SUFFER_UNREACHABLE();
    }

    math::storeFloat4x4(&m_proj, proj);
    math::storeFloat4x4(&m_viewProj, math::loadFloat4x4(&m_view) * proj);
}

}
