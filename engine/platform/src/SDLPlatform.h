#pragma once

// deps
#include <suffer/core/Core.h>

// target
#include "suffer/platform/IPlatform.h"

namespace suffer::platform {

class SDLPlatform final : public IPlatform {
public:
    [[nodiscard]] static core::Scope<SDLPlatform> Create();

    ~SDLPlatform() override;

    SDLPlatform(const SDLPlatform&) = delete;
    SDLPlatform& operator=(const SDLPlatform&) = delete;
    SDLPlatform(SDLPlatform&&) = delete;
    SDLPlatform& operator=(SDLPlatform&&) = delete;

    [[nodiscard]] core::Scope<IWindow> CreateWindow(const WindowDesc& desc) override;

    void PollEvents() override;
    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

    [[nodiscard]] const KeyboardState& GetKeyboard() const noexcept override { return m_Keyboard; }
    [[nodiscard]] const MouseState& GetMouse() const noexcept override { return m_Mouse; }

    void SetWindowRelativeMouseMode(IWindow& window, bool enabled) override;

private:
    SDLPlatform() = default;
    [[nodiscard]] bool Init();

    void UpdateKeyboard();
    void UpdateMouse();

private:
    bool m_VideoInitialized = false;
    bool m_ShouldClose = false;

    KeyboardState m_Keyboard{};
    MouseState m_Mouse{};
};

}
