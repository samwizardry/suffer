#pragma once

// deps
#include <SDL3/SDL.h>
#include <suffer/core/Core.h>

// target
#include "suffer/platform/IWindow.h"
#include "SDLPlatform.h"

namespace suffer::platform {

class SDLWindow final : public IWindow
{
private:
    uint32_t m_windowId = 0;
    SDL_Window* m_window = nullptr;
    void* m_nativeWindowHandle = nullptr;
    void* m_nativeDisplayHandle = nullptr;

    core::Scope<IGLContext> m_glContext = nullptr;

    bool m_shouldClose = false;

public:
    [[nodiscard]] static core::Scope<SDLWindow> create(const WindowDesc& desc);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] bool shouldClose() const noexcept override { return m_shouldClose; }

    [[nodiscard]] uint32_t getWindowId() const noexcept override { return m_windowId; }
    [[nodiscard]] void* getPlatformWindowHandle() noexcept override { return m_window; }
    [[nodiscard]] void* getNativeWindowHandle() noexcept override { return m_nativeWindowHandle; }
    [[nodiscard]] void* getNativeDisplayHandle() noexcept override { return m_nativeDisplayHandle; }
    [[nodiscard]] IGLContext* getGLContext() noexcept override { return m_glContext.get(); }

private:
    SDLWindow() = default;
    [[nodiscard]] bool init(const WindowDesc& desc);
};

}
