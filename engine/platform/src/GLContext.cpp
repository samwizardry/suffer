// decl
#include "GLContext.h"

// std
#include <memory>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>

// target
#include "Constants.h"

namespace suffer::platform {

GLContext::~GLContext()
{
    if (m_nativeGLContext)
    {
        SDL_GL_DestroyContext(m_nativeGLContext);
        m_nativeGLContext = nullptr;
    }

    m_window = nullptr;
}

core::Scope<GLContext> GLContext::create(SDL_Window* window)
{
    auto glContext = core::Scope<GLContext>(new GLContext());
    if (!glContext->init(window))
    {
        return nullptr;
    }

    return glContext;
}

bool GLContext::init(SDL_Window* window)
{
    if (!window)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "Window was null.");
        return false;
    }

    m_window = window;
    m_nativeGLContext = SDL_GL_CreateContext(m_window);
    if (!m_nativeGLContext)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GL_CreateContext failed. {}", SDL_GetError());
        return false;
    }

    return true;
}

void GLContext::present()
{
    SDL_GL_SwapWindow(m_window);
}

void GLContext::setVSync(bool enabled)
{
    SDL_GL_SetSwapInterval(enabled ? 1 : 0);
}

}
