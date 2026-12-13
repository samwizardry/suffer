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
public:
    [[nodiscard]] static core::Scope<SDLWindow> Create(const WindowDesc& desc, SDLPlatform& platform);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] uint32_t GetWindowId() const noexcept override { return m_WindowId; }
    [[nodiscard]] void* GetPlatformWindowHandle() noexcept override { return static_cast<void*>(m_Window); }
    [[nodiscard]] void* GetNativeWindowHandle() noexcept override { return m_NativeWindowHandle; }
    [[nodiscard]] void* GetNativeDisplayHandle() noexcept override { return m_NativeDisplayHandle; }

    [[nodiscard]] bool ShouldClose() const noexcept override { return m_ShouldClose; }

    [[nodiscard]] IGLContext* GetGLContext() noexcept override { return m_GLContext.get(); }

private:
    explicit SDLWindow(SDLPlatform& platform);
    [[nodiscard]] bool Init(const WindowDesc& desc);

private:
    SDLPlatform& m_Platform;

    uint32_t m_WindowId = 0;
    SDL_Window* m_Window = nullptr;
    void* m_NativeWindowHandle = nullptr;
    void* m_NativeDisplayHandle = nullptr;

    core::Scope<IGLContext> m_GLContext = nullptr;

    bool m_ShouldClose = false;
};

}
