// decl
#include "SDLWindow.h"

// std
#include <algorithm>
#include <cstdint>

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>

// target
#include "Constants.h"

namespace {

SDL_WindowFlags toSDLWindowFlags(suffer::platform::WindowHints windowHints)
{
    SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY;

    if (suffer::core::hasFlag(windowHints, suffer::platform::WindowHints::Resizable))
    {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    return flags;
}

}

namespace suffer::platform {

SDLWindow::~SDLWindow()
{
    m_nativeDisplayHandle = nullptr;
    m_nativeWindowHandle = nullptr;

    if (m_window)
    {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    m_windowId = 0;
}

core::Scope<SDLWindow> SDLWindow::create(const WindowDesc& desc)
{
    auto window = core::Scope<SDLWindow>{ new SDLWindow{} };
    if (!window->init(desc))
    {
        return nullptr;
    }
    return window;
}

bool SDLWindow::init(const WindowDesc& desc)
{
    const SDL_WindowFlags windowFlags = toSDLWindowFlags(desc.windowHints);

    switch (desc.graphicsAPIHint)
    {
    case GraphicsAPIHint::D3D12:
        break;
    default:
        SUFFER_LOG_ERROR(PlatformLogCategory, "Graphics API not supported.");
        return false;
    }

    m_window = SDL_CreateWindow(
        desc.title.c_str(),
        static_cast<int>(desc.width),
        static_cast<int>(desc.height),
        windowFlags);

    if (!m_window)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_CreateWindow failed. {}", SDL_GetError());
        return false;
    }

    m_windowId = SDL_GetWindowID(m_window);
    if (m_windowId == 0)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowID failed. {}", SDL_GetError());
        return false;
    }

    const SDL_PropertiesID props = SDL_GetWindowProperties(m_window);
    if (props == 0)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowProperties failed. {}", SDL_GetError());
        return false;
    }

#ifdef SUFFER_PLATFORM_WINDOWS
    m_nativeWindowHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#elifdef SUFFER_PLATFORM_LINUX
    m_nativeDisplayHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
    m_nativeWindowHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
    if (!m_nativeWindowHandle)
    {
        m_nativeDisplayHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
        m_nativeWindowHandle = reinterpret_cast<void*>(static_cast<std::uintptr_t>(SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)));
    }
#endif

    return true;
}

Extent2D SDLWindow::getLogicalSize() const noexcept
{
    int w{};
    int h{};
    if (SDL_GetWindowSize(m_window, &w, &h))
    {
        return Extent2D{
            .width = static_cast<std::uint32_t>(std::max(0, w)),
            .height = static_cast<std::uint32_t>(std::max(0, h)) };
    }

    SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowSize failed. {}", SDL_GetError());
    return {};
}

Extent2D SDLWindow::getPixelSize() const noexcept
{
    int w{};
    int h{};
    if (SDL_GetWindowSizeInPixels(m_window, &w, &h))
    {
        return Extent2D{
            .width = static_cast<std::uint32_t>(std::max(0, w)),
            .height = static_cast<std::uint32_t>(std::max(0, h)) };
    }

    SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowSizeInPixels failed. {}", SDL_GetError());
    return {};
}

float SDLWindow::getDisplayScale() const noexcept
{
    const float scale = SDL_GetWindowDisplayScale(m_window);
    if (scale == 0.0f)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowDisplayScale failed. {}", SDL_GetError());
        return 1.0f;
    }

    return scale;
}

}
