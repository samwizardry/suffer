#pragma once

// std
#include <memory>

// third party
#include <SDL3/SDL.h>

// current target
#include "suffer/platform/IGLContext.h"

namespace suffer::platform {

class GLContext final : public IGLContext
{
public:
    [[nodiscard]] static std::unique_ptr<GLContext> Create(SDL_Window* window);

    ~GLContext() override;

    GLContext(const GLContext&) = delete;
    GLContext& operator=(const GLContext&) = delete;
    GLContext(GLContext&&) = delete;
    GLContext& operator=(GLContext&&) = delete;

    [[nodiscard]] GLLoadFunc GetProcAddressLoader() const noexcept override { return SDL_GL_GetProcAddress; }

    void SwapBuffers() override;
    void SetVSync(bool enabled) override;

private:
    GLContext() = default;
    [[nodiscard]] bool Init(SDL_Window* window);

    SDL_Window* m_Window = nullptr;
    SDL_GLContext m_NativeGLContext = nullptr;
};

}
