// declaration
#include "SDLWindow.h"

// third party
#include <suffer/core/Log.h>

// current target
#include "GLContext.h"

namespace suffer::platform {

static SDL_WindowFlags ToSDLWindowFlags(WindowHints windowHints)
{
    SDL_WindowFlags flags = 0;

    if ((windowHints & WindowHints::Resizable) != 0)
    {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    return flags;
}

std::unique_ptr<SDLWindow> SDLWindow::Create(const WindowDesc& desc)
{
    auto window = std::unique_ptr<SDLWindow>(new SDLWindow());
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
    default:
        core::Log::Info(std::string{ "Graphics API not supported" });
        return false;
    }

    m_Window = SDL_CreateWindow(
        desc.Title.c_str(),
        static_cast<int>(desc.Width),
        static_cast<int>(desc.Height),
        windowFlags);

    if (!m_Window)
    {
        core::Log::Info(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
        return false;
    }

    switch (desc.GraphicsAPIHint)
    {
    case GraphicsAPIHint::OpenGL:
        m_GLContext = GLContext::Create(m_Window);
        if (!m_GLContext)
        {
            core::Log::Info("Failed to create gl context.");
            return false;
        }
        break;
    default:
        core::Log::Info("Graphics API not supported.");
        return false;
    }

    m_WindowHandle.PlatformWindow = m_Window;

    SDL_PropertiesID props = SDL_GetWindowProperties(m_Window);

#if defined(_WIN32)
    m_WindowHandle.NativeWindow = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#elif defined(__linux__)
    m_WindowHandle.NativeDisplay = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
    m_WindowHandle.NativeWindow = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
    if (!m_WindowHandle.NativeWindow)
    {
        m_WindowHandle.NativeDisplay = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
        m_WindowHandle.NativeWindow = reinterpret_cast<void*>(static_cast<std::uintptr_t>(SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)));
    }
#endif

    return true;
}

SDLWindow::SDLWindow()
    : m_WindowHandle{}
{
}

SDLWindow::~SDLWindow()
{
    m_WindowHandle = {};
    m_GLContext.reset();
    if (m_Window)
    {
        SDL_DestroyWindow(m_Window);
        m_Window = nullptr;
    }
}

}
