#pragma once

// std
#include <cstdint>

// deps
#include <suffer/core/Math.h>
#include <suffer/platform/Input.h>

namespace suffer::renderer {

enum class ProjectionType : uint8_t
{
    Orthographic,
    Perspective
};

class Camera
{
private:
    static constexpr float SensitivityConstant = 0.022f;

    math::float4x4 m_view{};
    math::float4x4 m_proj{};
    math::float4x4 m_viewProj{};

    math::float3 m_position{ 0.0f, 0.0f, 10.0f };

    // TBD: перенести в объект на сцене
    float m_yaw{ 0.0f };
    float m_pitch{ 0.0f };

    ProjectionType m_type;
    float m_viewWidth;
    float m_viewHeight;
    float m_fovY;
    float m_orthoSize;
    float m_nearZ;
    float m_farZ;

    // TBD: перенести в объект на сцене
    float m_moveSpeed{ 10.0f };
    float m_sensitivity{ 0.6f };

public:
    explicit Camera(ProjectionType type, float viewWidth, float viewHeight, float fovY = 85.0f, float orthoSize = 10.0f, float nearZ = 0.1f, float farZ = 1000.0f);

    [[nodiscard]] const math::float4x4& getView() const noexcept { return m_view; }
    [[nodiscard]] const math::float4x4& getProjection() const noexcept { return m_proj; }
    [[nodiscard]] const math::float4x4& getViewProjection() const noexcept { return m_viewProj; }
    [[nodiscard]] math::vec getPosition() const noexcept { return math::load(m_position); }

    // TBD: перенести в объект на сцене
    void update(float dt, const platform::KeyboardState& keyboard, const platform::MouseState& mouse);

    [[nodiscard]] ProjectionType getProjectionType() const noexcept { return m_type; }
    [[nodiscard]] float getFovY() const noexcept { return m_fovY; }
    [[nodiscard]] float getViewWidth() const noexcept { return m_viewWidth; }
    [[nodiscard]] float getViewHeight() const noexcept { return m_viewHeight; }
    [[nodiscard]] float getNearZ() const noexcept { return m_nearZ; }
    [[nodiscard]] float getFarZ() const noexcept { return m_farZ; }
    [[nodiscard]] float getOrthoSize() const noexcept { return m_orthoSize; }

    void setProjectionType(ProjectionType type) noexcept;
    void setViewWidth(float viewWidth) noexcept;
    void setViewHeight(float viewHeight) noexcept;
    void setViewportSize(float viewWidth, float viewHeight) noexcept;
    void setFovY(float fovY) noexcept;
    void setOrthoSize(float orthoSize) noexcept;
    void setNearZ(float nearZ) noexcept;
    void setFarZ(float farZ) noexcept;
    void setNearZFarZ(float nearZ, float farZ) noexcept;

private:
    void calculateProjection() noexcept;
};

}
