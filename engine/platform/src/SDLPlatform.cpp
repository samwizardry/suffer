// decl
#include "SDLPlatform.h"

// std
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/core/events/Events.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/Input.h>

// target
#include "Constants.h"
#include "SDLWindow.h"

namespace {

suffer::platform::MouseButtons toMouseButtons(Uint8 button)
{
    switch (button)
    {
    case SDL_BUTTON_LEFT:   return suffer::platform::MouseButtons::Left;
    case SDL_BUTTON_MIDDLE: return suffer::platform::MouseButtons::Middle;
    case SDL_BUTTON_RIGHT:  return suffer::platform::MouseButtons::Right;
    case SDL_BUTTON_X1:     return suffer::platform::MouseButtons::X1;
    case SDL_BUTTON_X2:     return suffer::platform::MouseButtons::X2;
    default:                return suffer::platform::MouseButtons::None;
    }
}

}

namespace suffer::platform {

static_assert(static_cast<int>(Scancode::SCANCODE_COUNT) == SDL_SCANCODE_COUNT);
static_assert(static_cast<std::uint8_t>(MouseButtons::Left) == SDL_BUTTON_LMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Middle) == SDL_BUTTON_MMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Right) == SDL_BUTTON_RMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X1) == SDL_BUTTON_X1MASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X2) == SDL_BUTTON_X2MASK);

core::Scope<IPlatform> createPlatform(core::EventBus& bus)
{
    return SDLPlatform::create(bus);
}

void showFatalErrorDialog(std::string_view title, std::string_view message)
{
    const std::string titleStr{ title };
    const std::string messageStr{ message };
    (void)SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, titleStr.c_str(), messageStr.c_str(), nullptr);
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
    m_keyboard.pressed.reset();
    m_keyboard.released.reset();

    m_mouse.deltaX = 0.0f;
    m_mouse.deltaY = 0.0f;
    m_mouse.scrollX = 0.0f;
    m_mouse.scrollY = 0.0f;
    m_mouse.pressed = MouseButtons::None;
    m_mouse.released = MouseButtons::None;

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
                    .width = static_cast<std::uint32_t>(std::max(0, event.window.data1)),
                    .height = static_cast<std::uint32_t>(std::max(0, event.window.data2))
                });
            break;

        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
        {
            float scale{};
            SDL_Window* window = SDL_GetWindowFromID(event.window.windowID);
            if (window != nullptr)
            {
                scale = SDL_GetWindowDisplayScale(window);
                if (scale == 0.0f)
                {
                    SUFFER_LOG_WARN(PlatformLogCategory, "SDL_GetWindowDisplayScale failed. {}", SDL_GetError());
                    scale = 1.0f;
                }
            }
            else
            {
                SUFFER_LOG_WARN(PlatformLogCategory, "SDL_GetWindowFromID ({}) failed. {}", event.window.windowID, SDL_GetError());
                scale = 1.0f;
            }

            m_events.enqueue(
                core::WindowDisplayScaleChangedEvent{
                    .windowId = event.window.windowID,
                    .scale = scale > 0.0f ? scale : 1.0f
                });
            break;
        }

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
            resetInputState();
            if (SDL_Window* window = SDL_GetWindowFromID(event.window.windowID))
            {
                if (!SDL_SetWindowRelativeMouseMode(window, false))
                {
                    SUFFER_LOG_WARN(PlatformLogCategory, "SDL_SetWindowRelativeMouseMode failed. {}", SDL_GetError());
                }
            }
            else
            {
                SUFFER_LOG_WARN(PlatformLogCategory, "SDL_GetWindowFromID ({}) failed. {}", event.window.windowID, SDL_GetError());
            }

            m_events.enqueue(
                core::WindowFocusEvent{
                    .windowId = event.window.windowID,
                    .focused = false
                });
            break;

        case SDL_EVENT_KEY_DOWN:
            if (!event.key.repeat)
            {
                const auto sc = static_cast<std::size_t>(event.key.scancode);
                if (sc < KeyboardState::ScancodeCount)
                {
                    m_keyboard.keys[sc] = true;
                    m_keyboard.pressed[sc] = true;
                }
            }
            break;

        case SDL_EVENT_KEY_UP:
        {
            const auto sc = static_cast<std::size_t>(event.key.scancode);
            if (sc < KeyboardState::ScancodeCount)
            {
                m_keyboard.keys[sc] = false;
                m_keyboard.released[sc] = true;
            }
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            const MouseButtons mask = toMouseButtons(event.button.button);
            m_mouse.buttons |= mask;
            m_mouse.pressed |= mask;
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            const MouseButtons mask = toMouseButtons(event.button.button);
            core::clearFlag(m_mouse.buttons, mask);
            m_mouse.released |= mask;
            break;
        }

        case SDL_EVENT_MOUSE_MOTION:
            m_mouse.x = event.motion.x;
            m_mouse.y = event.motion.y;
            m_mouse.deltaX += event.motion.xrel;
            m_mouse.deltaY += event.motion.yrel;
            break;

        case SDL_EVENT_MOUSE_WHEEL:
        {
            const float sign = (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) ? -1.0f : 1.0f;
            m_mouse.scrollX += event.wheel.x * sign;
            m_mouse.scrollY += event.wheel.y * sign;
            break;
        }

        default:
            break;
        }
    }
}

void SDLPlatform::close()
{
    m_shouldClose = true;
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
        m_mouse.deltaX = 0.0f;
        m_mouse.deltaY = 0.0f;
    }
}

void SDLPlatform::resetInputState() noexcept
{
    m_keyboard.released |= m_keyboard.keys;
    m_keyboard.keys.reset();
    m_keyboard.pressed.reset();

    m_mouse.deltaX = 0.0f;
    m_mouse.deltaY = 0.0f;
    m_mouse.scrollX = 0.0f;
    m_mouse.scrollY = 0.0f;
    m_mouse.relativeModeEnabled = false;

    m_mouse.released |= m_mouse.buttons;
    m_mouse.buttons = MouseButtons::None;
    m_mouse.pressed = MouseButtons::None;
}

}
