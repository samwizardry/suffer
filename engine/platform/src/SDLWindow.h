#pragma once

// third party
#include <SDL3/SDL.h>

// current target
#include "suffer/platform/IWindow.h"

namespace suffer::platform {

class SDLWindow final : public IWindow
{
public:
    [[nodiscard]] static std::unique_ptr<SDLWindow> Create(const WindowDesc& desc);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] const WindowHandle& GetWindowHandle() const noexcept override { return m_WindowHandle; }
    [[nodiscard]] IGLContext* GetGLContext() const noexcept override { return m_GLContext.get(); }

    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

private:
    SDLWindow();

    [[nodiscard]] bool Init(const WindowDesc& desc);

private:
    SDL_Window* m_Window = nullptr;
    bool m_ShouldClose = false;
    WindowHandle m_WindowHandle;
    std::unique_ptr<IGLContext> m_GLContext = nullptr;
};

}
