#pragma once

// std
#include <cstdint>

// deps
#include <suffer/core/Core.h>
#include <suffer/platform/IWindow.h>

struct SDL_Window;

namespace suffer::platform {

class SDLWindow final : public IWindow
{
private:
    std::uint32_t m_windowId = 0;
    SDL_Window* m_window = nullptr;
    void* m_nativeWindowHandle = nullptr;
    void* m_nativeDisplayHandle = nullptr;

public:
    [[nodiscard]] static core::Scope<SDLWindow> create(const WindowDesc& desc);

    ~SDLWindow() override;

    SDLWindow(const SDLWindow&) = delete;
    SDLWindow& operator=(const SDLWindow&) = delete;
    SDLWindow(SDLWindow&&) = delete;
    SDLWindow& operator=(SDLWindow&&) = delete;

    [[nodiscard]] std::uint32_t getWindowId() const noexcept override { return m_windowId; }
    [[nodiscard]] void* getPlatformWindowHandle() noexcept override { return m_window; }
    [[nodiscard]] void* getNativeWindowHandle() noexcept override { return m_nativeWindowHandle; }
    [[nodiscard]] void* getNativeDisplayHandle() noexcept override { return m_nativeDisplayHandle; }

    [[nodiscard]] Extent2D getLogicalSize() const noexcept override;
    [[nodiscard]] Extent2D getPixelSize() const noexcept override;
    [[nodiscard]] float getDisplayScale() const noexcept override;

private:
    SDLWindow() = default;
    [[nodiscard]] bool init(const WindowDesc& desc);
};

}
