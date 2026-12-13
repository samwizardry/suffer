// decl
#include "SDLWindow.h"

// std
#include <memory>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>

// target
#include "suffer/platform/IWindow.h"
#include "Constants.h"
#include "GLContext.h"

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

namespace suffer::platform {

SDLWindow::~SDLWindow()
{
    m_glContext.reset();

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
    SDL_WindowFlags windowFlags = toSDLWindowFlags(desc.windowHints);

    switch (desc.graphicsAPIHint)
    {
    case GraphicsAPIHint::OpenGL:
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        windowFlags |= SDL_WINDOW_OPENGL;
        break;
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
    case GraphicsAPIHint::OpenGL:
        m_glContext = GLContext::create(m_window);
        if (!m_glContext)
        {
            SUFFER_LOG_ERROR(PlatformLogCategory, "GLContext creation failed.");
            return false;
        }
        break;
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
