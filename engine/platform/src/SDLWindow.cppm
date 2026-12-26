module;

#include <SDL3/SDL.h>

#include <suffer/core/CoreMacros.h>
#include <suffer/core/LogMacros.h>

export module suffer.platform.sdlwindow;

import std;

export import suffer.platform.window;
export import suffer.platform.constants;

namespace {

SDL_WindowFlags toSDLWindowFlags(suffer::platform::WindowHints windowHints)
{
    SDL_WindowFlags flags = 0;

    if (suffer::core::hasFlag(windowHints, suffer::platform::WindowHints::Resizable))
    {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    return flags;
}

}

export namespace suffer::platform {

class SDLWindow final : public IWindow
{
private:
    std::uint32_t m_windowId = 0;
    SDL_Window* m_window = nullptr;
    void* m_nativeWindowHandle = nullptr;
    void* m_nativeDisplayHandle = nullptr;

public:
    [[nodiscard]] static core::Scope<SDLWindow> create(const WindowDesc& desc);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] std::uint32_t getWindowId() const noexcept override { return m_windowId; }
    [[nodiscard]] void* getPlatformWindowHandle() noexcept override { return m_window; }
    [[nodiscard]] void* getNativeWindowHandle() noexcept override { return m_nativeWindowHandle; }
    [[nodiscard]] void* getNativeDisplayHandle() noexcept override { return m_nativeDisplayHandle; }

private:
    SDLWindow() = default;
    [[nodiscard]] bool init(const WindowDesc& desc);
};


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

    switch (desc.graphicsAPIHint)
    {
    case GraphicsAPIHint::D3D12:
        break;
    default:
        SUFFER_LOG_ERROR(PlatformLogCategory, "Graphics API not supported.");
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
#elif defined(SUFFER_PLATFORM_LINUX)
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

}
