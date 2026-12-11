#pragma once

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Core.h>

// target
#include "suffer/platform/IWindow.h"

namespace suffer::platform {

class SDLWindow final : public IWindow
{
public:
    [[nodiscard]] static core::Scope<SDLWindow> Create(const WindowDesc& desc);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] const WindowHandle& GetWindowHandle() const noexcept override { return m_WindowHandle; }
    [[nodiscard]] IGLContext* GetGLContext() noexcept override { return m_GLContext.get(); }

    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

private:
    SDLWindow();
    [[nodiscard]] bool Init(const WindowDesc& desc);

    SDL_Window* m_Window = nullptr;
    bool m_ShouldClose = false;
    WindowHandle m_WindowHandle;
    core::Scope<IGLContext> m_GLContext = nullptr;
};

}
