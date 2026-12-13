#pragma once

// std
#include <cstdint>
#include <span>
#include <functional>

// deps
#include <suffer/core/Core.h>

// target
#include "IWindow.h"
#include "Input.h"

namespace suffer::platform {

using RawEventCallback = std::function<void(const void* nativeEvent)>;

class IPlatform {
public:
    virtual ~IPlatform() = default;
    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    [[nodiscard]] virtual core::Scope<IWindow> createWindow(const WindowDesc& desc) = 0;

    virtual void pollEvents() = 0;

    [[nodiscard]] virtual bool shouldClose() const noexcept = 0;

    [[nodiscard]] virtual const KeyboardState& getKeyboard() const noexcept = 0;
    [[nodiscard]] virtual const MouseState& getMouse() const noexcept = 0;

    virtual void setWindowRelativeMouseMode(IWindow& window, bool enabled) = 0;

protected:
    IPlatform() = default;
};

[[nodiscard]] core::Scope<IPlatform> createPlatform();

}
