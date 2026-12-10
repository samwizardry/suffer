#pragma once

// std
#include <memory>

// target
#include "suffer/platform/IWindow.h"
#include "suffer/platform/Input.h"

namespace suffer::platform {

class IPlatform {
public:
    virtual ~IPlatform() = default;
    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    [[nodiscard]] virtual std::unique_ptr<IWindow> CreateWindow(const WindowDesc& desc) = 0;

    virtual void PollEvents() = 0;
    [[nodiscard]] virtual bool ShouldClose() const noexcept = 0;

    [[nodiscard]] virtual const KeyboardState& GetKeyboard() const noexcept = 0;
    [[nodiscard]] virtual const MouseState& GetMouse() const noexcept = 0;

    virtual void SetWindowRelativeMouseMode(IWindow& window, bool enabled) = 0;

protected:
    IPlatform() = default;
};

[[nodiscard]] std::unique_ptr<IPlatform> CreatePlatform();

}
