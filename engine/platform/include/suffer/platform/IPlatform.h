#pragma once

// std
#include <string_view>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/Input.h>

namespace suffer::platform {

class IPlatform
{
public:
    virtual ~IPlatform() = default;
    IPlatform(const IPlatform&) = delete;
    IPlatform& operator=(const IPlatform&) = delete;
    IPlatform(IPlatform&&) = delete;
    IPlatform& operator=(IPlatform&&) = delete;

    [[nodiscard]] virtual bool shouldClose() const noexcept = 0;

    [[nodiscard]] virtual core::Scope<IWindow> createWindow(const WindowDesc& desc) = 0;

    virtual void pollEvents() = 0;
    virtual void close() = 0;

    [[nodiscard]] virtual const KeyboardState& getKeyboard() const noexcept = 0;
    [[nodiscard]] virtual const MouseState& getMouse() const noexcept = 0;

    virtual void setWindowRelativeMouseMode(IWindow& window, bool enabled) = 0;

protected:
    IPlatform() = default;
};

[[nodiscard]] core::Scope<IPlatform> createPlatform(core::EventBus& bus);
void showFatalErrorDialog(std::string_view title, std::string_view message);

}
