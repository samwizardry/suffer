#pragma once

// deps
#include <suffer/core/Core.h>
#include <SDL3/SDL.h>

// target
#include "suffer/platform/IGLContext.h"

namespace suffer::platform {

class GLContext final : public IGLContext
{
private:
    SDL_Window* m_window = nullptr;
    SDL_GLContext m_nativeGLContext = nullptr;

public:
    [[nodiscard]] static core::Scope<GLContext> create(SDL_Window* window);

    ~GLContext() override;

    GLContext(const GLContext&) = delete;
    GLContext& operator=(const GLContext&) = delete;
    GLContext(GLContext&&) = delete;
    GLContext& operator=(GLContext&&) = delete;

    [[nodiscard]] GLLoadFunc getProcAddressLoader() const noexcept override { return SDL_GL_GetProcAddress; }

    void present() override;
    void setVSync(bool enabled) override;

private:
    GLContext() = default;
    [[nodiscard]] bool init(SDL_Window* window);
};

}
