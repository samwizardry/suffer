export module suffer.platform;

import std;

export import suffer.core;
export import suffer.core.eventbus;
export import suffer.platform.input;
export import suffer.platform.window;

export namespace suffer::platform {

class IPlatform {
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

}
