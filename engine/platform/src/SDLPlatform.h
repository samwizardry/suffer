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
    bool m_videoInitialized = false;
    bool m_shouldClose = false;

    KeyboardState m_keyboard{};
    MouseState m_mouse{};

public:
    [[nodiscard]] static core::Scope<SDLPlatform> create();

    ~SDLPlatform() override;

    SDLPlatform(const SDLPlatform&) = delete;
    SDLPlatform& operator=(const SDLPlatform&) = delete;
    SDLPlatform(SDLPlatform&&) = delete;
    SDLPlatform& operator=(SDLPlatform&&) = delete;

    [[nodiscard]] core::Scope<IWindow> createWindow(const WindowDesc& desc) override;

    void pollEvents() override;

    [[nodiscard]] bool shouldClose() const noexcept override { return m_shouldClose; }
    [[nodiscard]] const KeyboardState& getKeyboard() const noexcept override { return m_keyboard; }
    [[nodiscard]] const MouseState& getMouse() const noexcept override { return m_mouse; }

    void setWindowRelativeMouseMode(IWindow& window, bool enabled) override;

private:
    SDLPlatform() = default;
    [[nodiscard]] bool init();

    void updateKeyboard();
    void updateMouse();
};

}
