#pragma once

// std
#include <vector>
#include <cstdint>

// deps
#include <suffer/core/Core.h>

// target
#include "suffer/platform/IPlatform.h"

namespace suffer::platform {

class SDLPlatform final : public IPlatform {
private:
    bool m_VideoInitialized = false;
    bool m_ShouldClose = false;

    std::vector<IWindow*> m_Windows;

    std::vector<PlatformEvent> m_Events;
    RawEventCallback m_RawEventCallback{ nullptr };

    KeyboardState m_Keyboard{};
    MouseState m_Mouse{};

public:
    [[nodiscard]] static core::Scope<SDLPlatform> Create();

    ~SDLPlatform() override;

    SDLPlatform(const SDLPlatform&) = delete;
    SDLPlatform& operator=(const SDLPlatform&) = delete;
    SDLPlatform(SDLPlatform&&) = delete;
    SDLPlatform& operator=(SDLPlatform&&) = delete;

    [[nodiscard]] core::Scope<IWindow> CreateWindow(const WindowDesc& desc) override;
    [[nodiscard]] IWindow* GetWindowById(uint32_t id) override;
    [[nodiscard]] const IWindow* GetWindowById(uint32_t id) const override;

    void PollEvents() override;
    [[nodiscard]] std::span<const PlatformEvent> GetEvents() const noexcept override;
    void SetRawEventCallback(RawEventCallback callback) override;

    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

    [[nodiscard]] const KeyboardState& GetKeyboard() const noexcept override { return m_Keyboard; }
    [[nodiscard]] const MouseState& GetMouse() const noexcept override { return m_Mouse; }

    void SetWindowRelativeMouseMode(IWindow& window, bool enabled) override;

    void UnregisterWindow(const IWindow* window);

private:
    SDLPlatform() = default;
    [[nodiscard]] bool Init();

    void UpdateKeyboard();
    void UpdateMouse();

};

}
