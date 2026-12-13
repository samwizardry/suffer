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
#include "SDLPlatform.h"
#include "GLContext.h"

namespace {

SDL_WindowFlags ToSDLWindowFlags(suffer::platform::WindowHints windowHints)
{
    SDL_WindowFlags flags = 0;

    if (suffer::core::HasFlag(windowHints, suffer::platform::WindowHints::Resizable))
    {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    return flags;
}

}

namespace suffer::platform {

SDLWindow::SDLWindow(SDLPlatform& platform)
    : m_Platform{ platform }
{
}

SDLWindow::~SDLWindow()
{
    m_GLContext.reset();

    m_NativeDisplayHandle = nullptr;
    m_NativeWindowHandle = nullptr;

    if (m_Window)
    {
        SDL_DestroyWindow(m_Window);
        m_Window = nullptr;
    }

    m_WindowId = 0;

    m_Platform.UnregisterWindow(this);
}

core::Scope<SDLWindow> SDLWindow::Create(const WindowDesc& desc, SDLPlatform& platform)
{
    auto window = core::Scope<SDLWindow>{ new SDLWindow{ platform } };
    if (!window->Init(desc))
    {
        return nullptr;
    }
    return window;
}

bool SDLWindow::Init(const WindowDesc& desc)
{
    SDL_WindowFlags windowFlags = ToSDLWindowFlags(desc.WindowHints);

    switch (desc.GraphicsAPIHint)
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

    m_Window = SDL_CreateWindow(
        desc.Title.c_str(),
        static_cast<int>(desc.Width),
        static_cast<int>(desc.Height),
        windowFlags);

    if (!m_Window)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_CreateWindow failed. {}", SDL_GetError());
        return false;
    }

    m_WindowId = SDL_GetWindowID(m_Window);
    if (m_WindowId == 0)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowID failed. {}", SDL_GetError());
        return false;
    }

    switch (desc.GraphicsAPIHint)
    {
    case GraphicsAPIHint::OpenGL:
        m_GLContext = GLContext::Create(m_Window);
        if (!m_GLContext)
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

    const SDL_PropertiesID props = SDL_GetWindowProperties(m_Window);
    if (props == 0)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GetWindowProperties failed. {}", SDL_GetError());
        return false;
    }

#ifdef SUFFER_PLATFORM_WINDOWS
    m_NativeWindowHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#elif defined(SUFFER_PLATFORM_LINUX)
    m_NativeDisplayHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
    m_NativeWindowHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
    if (!m_NativeWindowHandle)
    {
        m_NativeDisplayHandle = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
        m_NativeWindowHandle = reinterpret_cast<void*>(static_cast<std::uintptr_t>(SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)));
    }
#endif

    return true;
}

}
