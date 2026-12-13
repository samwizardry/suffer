// decl
#include "SDLPlatform.h"

// std
#include <cassert>
#include <algorithm>
#include <memory>
#include <cstdint>
#include <cstddef>
#include <span>
#include <utility>

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>

// target
#include "suffer/platform/IPlatform.h"
#include "suffer/platform/IWindow.h"
#include "suffer/platform/Input.h"
#include "suffer/platform/Events.h"
#include "Constants.h"
#include "SDLWindow.h"

namespace suffer::platform {

static_assert(static_cast<int>(Scancode::SCANCODE_COUNT) == SDL_SCANCODE_COUNT);
static_assert(static_cast<std::uint8_t>(MouseButtons::Left) == SDL_BUTTON_LMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Middle) == SDL_BUTTON_MMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::Right) == SDL_BUTTON_RMASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X1) == SDL_BUTTON_X1MASK);
static_assert(static_cast<std::uint8_t>(MouseButtons::X2) == SDL_BUTTON_X2MASK);

core::Scope<IPlatform> CreatePlatform()
{
    return SDLPlatform::Create();
}

core::Scope<SDLPlatform> SDLPlatform::Create()
{
    auto platform = core::Scope<SDLPlatform>(new SDLPlatform());
    if (!platform->Init())
    {
        return nullptr;
    }
    return platform;
}

bool SDLPlatform::Init()
{
    m_VideoInitialized = SDL_InitSubSystem(SDL_INIT_VIDEO);
    if (!m_VideoInitialized)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_InitSubSystem failed. {}", SDL_GetError());
        return false;
    }

    return true;
}

SDLPlatform::~SDLPlatform()
{
    assert(m_Windows.empty());

    if (m_VideoInitialized)
    {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }
}

core::Scope<IWindow> SDLPlatform::CreateWindow(const WindowDesc& desc)
{
    core::Scope<IWindow> window{ SDLWindow::Create(desc, *this) };
    if (window)
    {
        m_Windows.push_back(window.get());
    }
    return window;
}

IWindow* SDLPlatform::GetWindowById(uint32_t id)
{
    for (IWindow* window : m_Windows)
    {
        if (window->GetWindowId() == id)
        {
            return window;
        }
    }
    return nullptr;
}

const IWindow* SDLPlatform::GetWindowById(uint32_t id) const
{
    for (const IWindow* window : m_Windows)
    {
        if (window->GetWindowId() == id)
        {
            return window;
        }
    }
    return nullptr;
}

void SDLPlatform::PollEvents()
{
    m_Events.clear();

    m_Mouse.ScrollX = 0.0f;
    m_Mouse.ScrollY = 0.0f;

    SDL_Event event{};
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_EVENT_QUIT:
            m_ShouldClose = true;
            break;

        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            m_Events.emplace_back(WindowCloseEvent{ .WindowId = event.window.windowID });
            break;

        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            m_Events.emplace_back(
                WindowResizeEvent{
                    .WindowId = event.window.windowID,
                    .Width = static_cast<uint32_t>(event.window.data1),
                    .Height = static_cast<uint32_t>(event.window.data2)
                });
            break;

        case SDL_EVENT_WINDOW_MINIMIZED:
            m_Events.emplace_back(
                WindowMinimizedEvent{
                    .WindowId = event.window.windowID,
                    .Minimized = true
                });
            break;

        case SDL_EVENT_WINDOW_RESTORED:
            m_Events.emplace_back(
                WindowMinimizedEvent{
                    .WindowId = event.window.windowID,
                    .Minimized = false
                });
            break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            m_Events.emplace_back(
                WindowFocusEvent{
                    .WindowId = event.window.windowID,
                    .Focused = true
                });
            break;

        case SDL_EVENT_WINDOW_FOCUS_LOST:
            m_Events.emplace_back(
                WindowFocusEvent{
                    .WindowId = event.window.windowID,
                    .Focused = false
                });
            break;

        case SDL_EVENT_MOUSE_WHEEL:
            m_Mouse.ScrollX += event.wheel.x;
            m_Mouse.ScrollY += event.wheel.y;
            break;

        default:
            break;
        }

        if (m_RawEventCallback)
        {
            m_RawEventCallback(&event);
        }
    }

    UpdateKeyboard();
    UpdateMouse();
}

std::span<const PlatformEvent> SDLPlatform::GetEvents() const noexcept
{
    return std::span<const PlatformEvent>{ m_Events };
}

void SDLPlatform::SetRawEventCallback(RawEventCallback callback)
{
    //m_RawEventCallback = std::move(callback);
    m_RawEventCallback = callback;
}

void SDLPlatform::UpdateKeyboard()
{
    m_Keyboard.PrevKeys = m_Keyboard.Keys;
    int numkeys = 0;
    const bool* keys = SDL_GetKeyboardState(&numkeys);
    const size_t count = std::min(static_cast<size_t>(numkeys), KeyboardState::ScancodeCount);
    std::copy_n(keys, count, m_Keyboard.Keys.begin());
}

void SDLPlatform::UpdateMouse()
{
    m_Mouse.PrevButtons = m_Mouse.Buttons;

    SDL_MouseButtonFlags buttonFlags{};
    float x{};
    float y{};

    if (m_Mouse.RelativeModeEnabled)
    {
        buttonFlags = SDL_GetRelativeMouseState(&x, &y);
        m_Mouse.X = 0;
        m_Mouse.Y = 0;
        m_Mouse.DeltaX = x;
        m_Mouse.DeltaY = y;
    }
    else
    {
        buttonFlags = SDL_GetMouseState(&x, &y);
        m_Mouse.X = x;
        m_Mouse.Y = y;
        m_Mouse.DeltaX = 0;
        m_Mouse.DeltaY = 0;
    }

    m_Mouse.Buttons = static_cast<MouseButtons>(buttonFlags);
}

void SDLPlatform::SetWindowRelativeMouseMode(IWindow& window, bool enabled)
{
    if (!SDL_SetWindowRelativeMouseMode(static_cast<SDL_Window*>(window.GetPlatformWindowHandle()), enabled))
    {
        SUFFER_LOG_WARN(PlatformLogCategory, "SDL_SetWindowRelativeMouseMode failed. {}", SDL_GetError());
        return;
    }

    m_Mouse.RelativeModeEnabled = enabled;

    if (enabled)
    {
        SDL_GetRelativeMouseState(nullptr, nullptr);
    }
}

void SDLPlatform::UnregisterWindow(const IWindow* window)
{
    std::erase(m_Windows, window);
}

}
