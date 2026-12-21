#pragma once

// deps
#include <suffer/core/Core.h>
#include <suffer/core/EventBus.h>
#include <suffer/core/EventScope.h>

// target
#include "suffer/platform/IPlatform.h"
#include "suffer/platform/IWindow.h"
#include "suffer/platform/Input.h"

namespace suffer::platform {

class SDLPlatform final : public IPlatform {
private:
    bool m_videoInitialized = false;
    bool m_shouldClose = false;

    KeyboardState m_keyboard{};
    MouseState m_mouse{};

    core::EventScope m_events;

public:
    [[nodiscard]] static core::Scope<SDLPlatform> create(core::EventBus& bus);

    ~SDLPlatform() override;

    SDLPlatform(const SDLPlatform&) = delete;
    SDLPlatform& operator=(const SDLPlatform&) = delete;
    SDLPlatform(SDLPlatform&&) = delete;
    SDLPlatform& operator=(SDLPlatform&&) = delete;

    [[nodiscard]] bool shouldClose() const noexcept override { return m_shouldClose; }

    [[nodiscard]] core::Scope<IWindow> createWindow(const WindowDesc& desc) override;

    void pollEvents() override;
    void close() override;

    [[nodiscard]] const KeyboardState& getKeyboard() const noexcept override { return m_keyboard; }
    [[nodiscard]] const MouseState& getMouse() const noexcept override { return m_mouse; }

    void setWindowRelativeMouseMode(IWindow& window, bool enabled) override;

private:
    explicit SDLPlatform(core::EventBus& bus);
    [[nodiscard]] bool init();

    void updateKeyboard();
    void updateMouse();
};

}
