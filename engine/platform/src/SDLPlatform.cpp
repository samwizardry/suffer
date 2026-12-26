#include <suffer/platform/IPlatform.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>

#include <SDL3/SDL.h>

#include <suffer/core/Core.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/Events.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/Input.h>

#include "Constants.h"
#include "SDLWindow.h"

namespace suffer::platform {

static_assert(static_cast<int>(Scancode::SCANCODE_COUNT) == SDL_SCANCODE_COUNT);
static_assert(static_cast<std::uint8_t>(MouseButtons::Left) == SDL_BUTTON_LMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Middle) == SDL_BUTTON_MMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Right) == SDL_BUTTON_RMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X1) == SDL_BUTTON_X1MASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X2) == SDL_BUTTON_X2MASK);

class SDLPlatform final : public IPlatform
{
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

core::Scope<IPlatform> createPlatform(core::EventBus& bus)
{
    return SDLPlatform::create(bus);
}

SDLPlatform::SDLPlatform(core::EventBus& bus)
    : m_events{ bus }
{
}

SDLPlatform::~SDLPlatform()
{
    if (m_videoInitialized)
    {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }
}

core::Scope<SDLPlatform> SDLPlatform::create(core::EventBus& bus)
{
    auto platform = core::Scope<SDLPlatform>{ new SDLPlatform{ bus } };
    if (!platform->init())
    {
        return nullptr;
    }
    return platform;
}

bool SDLPlatform::init()
{
    m_videoInitialized = SDL_InitSubSystem(SDL_INIT_VIDEO);
    if (!m_videoInitialized)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_InitSubSystem failed. {}", SDL_GetError());
        return false;
    }

    return true;
}

core::Scope<IWindow> SDLPlatform::createWindow(const WindowDesc& desc)
{
    return SDLWindow::create(desc);
}

void SDLPlatform::pollEvents()
{
    m_mouse.scrollX = 0.0f;
    m_mouse.scrollY = 0.0f;

    SDL_Event event{};
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_EVENT_QUIT:
            m_shouldClose = true;
            break;

        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            m_events.enqueue(core::WindowCloseEvent{ .windowId = event.window.windowID });
            break;

        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            m_events.enqueue(
                core::WindowResizeEvent{
                    .windowId = event.window.windowID,
                    .width = static_cast<std::uint32_t>(event.window.data1),
                    .height = static_cast<std::uint32_t>(event.window.data2)
                });
            break;

        case SDL_EVENT_WINDOW_MINIMIZED:
            m_events.enqueue(
                core::WindowMinimizedEvent{
                    .windowId = event.window.windowID,
                    .minimized = true
                });
            break;

        case SDL_EVENT_WINDOW_RESTORED:
            m_events.enqueue(
                core::WindowMinimizedEvent{
                    .windowId = event.window.windowID,
                    .minimized = false
                });
            break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            m_events.enqueue(
                core::WindowFocusEvent{
                    .windowId = event.window.windowID,
                    .focused = true
                });
            break;

        case SDL_EVENT_WINDOW_FOCUS_LOST:
            m_events.enqueue(
                core::WindowFocusEvent{
                    .windowId = event.window.windowID,
                    .focused = false
                });
            break;

        case SDL_EVENT_MOUSE_WHEEL:
            m_mouse.scrollX += event.wheel.x;
            m_mouse.scrollY += event.wheel.y;
            break;

        default:
            break;
        }
    }

    updateKeyboard();
    updateMouse();
}

void SDLPlatform::close()
{
    SDL_Event event{};
    event.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&event);
}

void SDLPlatform::setWindowRelativeMouseMode(IWindow& window, bool enabled)
{
    if (!SDL_SetWindowRelativeMouseMode(static_cast<SDL_Window*>(window.getPlatformWindowHandle()), enabled))
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_SetWindowRelativeMouseMode failed. {}", SDL_GetError());
        return;
    }

    m_mouse.relativeModeEnabled = enabled;

    if (enabled)
    {
        SDL_GetRelativeMouseState(nullptr, nullptr);
    }
}

void SDLPlatform::updateKeyboard()
{
    m_keyboard.prevKeys = m_keyboard.keys;
    int numkeys = 0;
    const bool* keys = SDL_GetKeyboardState(&numkeys);
    const std::size_t count = std::min(static_cast<std::size_t>(numkeys), KeyboardState::ScancodeCount);
    std::copy_n(keys, count, m_keyboard.keys.begin());
}

void SDLPlatform::updateMouse()
{
    m_mouse.prevButtons = m_mouse.buttons;

    SDL_MouseButtonFlags buttonFlags{};
    float x{};
    float y{};

    if (m_mouse.relativeModeEnabled)
    {
        buttonFlags = SDL_GetRelativeMouseState(&x, &y);
        m_mouse.x = 0;
        m_mouse.y = 0;
        m_mouse.deltaX = x;
        m_mouse.deltaY = y;
    }
    else
    {
        buttonFlags = SDL_GetMouseState(&x, &y);
        m_mouse.x = x;
        m_mouse.y = y;
        m_mouse.deltaX = 0;
        m_mouse.deltaY = 0;
    }

    m_mouse.buttons = static_cast<MouseButtons>(buttonFlags);
}

} // namespace suffer::platform
