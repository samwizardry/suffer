// declaration
#include "GLContext.h"

// std
#include <string>

// third party
#include <suffer/core/Log.h>

// current target
#include "Constants.h"

namespace suffer::platform {

std::unique_ptr<GLContext> GLContext::Create(SDL_Window* window)
{
    auto glContext = std::unique_ptr<GLContext>(new GLContext());
    if (!glContext->Init(window))
    {
        return nullptr;
    }

    return glContext;
}

bool GLContext::Init(SDL_Window* window)
{
    if (!window)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "Window was null.");
        return false;
    }

    m_Window = window;
    m_NativeGLContext = SDL_GL_CreateContext(m_Window);
    if (!m_NativeGLContext)
    {
        SUFFER_LOG_ERROR(PlatformLogCategory, "SDL_GL_CreateContext failed: {}", SDL_GetError());
        return false;
    }

    return true;
}

GLContext::GLContext()
{
}

GLContext::~GLContext()
{
    if (m_NativeGLContext)
    {
        SDL_GL_DestroyContext(m_NativeGLContext);
        m_NativeGLContext = nullptr;
    }

    m_Window = nullptr;
}

void GLContext::SwapBuffers()
{
    SDL_GL_SwapWindow(m_Window);
}

void GLContext::SetVSync(bool enabled)
{
    SDL_GL_SetSwapInterval(enabled ? 1 : 0);
}

}
