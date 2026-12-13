#pragma once

// std
#include <cstdint>
#include <span>
#include <functional>

// deps
#include <suffer/core/Core.h>

// target
#include "suffer/platform/IWindow.h"
#include "suffer/platform/Input.h"
#include "suffer/platform/Events.h"

namespace suffer::platform {

using RawEventCallback = std::function<void(const void* nativeEvent)>;

class IPlatform {
public:
    virtual ~IPlatform() = default;
    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    [[nodiscard]] virtual core::Scope<IWindow> CreateWindow(const WindowDesc& desc) = 0;
    [[nodiscard]] virtual IWindow* GetWindowById(uint32_t id) = 0;
    [[nodiscard]] virtual const IWindow* GetWindowById(uint32_t id) const = 0;

    virtual void PollEvents() = 0;
    [[nodiscard]] virtual std::span<const PlatformEvent> GetEvents() const noexcept = 0;
    virtual void SetRawEventCallback(RawEventCallback callback) = 0;

    [[nodiscard]] virtual bool ShouldClose() const noexcept = 0;

    [[nodiscard]] virtual const KeyboardState& GetKeyboard() const noexcept = 0;
    [[nodiscard]] virtual const MouseState& GetMouse() const noexcept = 0;

    virtual void SetWindowRelativeMouseMode(IWindow& window, bool enabled) = 0;

protected:
    IPlatform() = default;
};

[[nodiscard]] core::Scope<IPlatform> CreatePlatform();

}
