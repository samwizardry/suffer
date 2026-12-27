#pragma once

// std
#include <cstdint>
#include <string>

// deps
#include <suffer/core/Core.h>

namespace suffer::platform {

enum class WindowHints : std::uint8_t
{
    None = 0,
    Resizable = 1 << 0
};

enum class GraphicsAPIHint : std::uint8_t
{
    None = 0,
    D3D12 = 2
};

struct Extent2D
{
    std::uint32_t width{ 0 };
    std::uint32_t height{ 0 };
};

struct WindowDesc
{
    std::string title = "Suffer";
    std::uint32_t width = 1280;
    std::uint32_t height = 720;
    WindowHints windowHints = WindowHints::None;
    GraphicsAPIHint graphicsAPIHint = GraphicsAPIHint::None;
};

class IWindow
{
public:
    virtual ~IWindow() = default;
    IWindow(const IWindow&) = delete;
    IWindow& operator=(const IWindow&) = delete;
    IWindow(IWindow&&) = delete;
    IWindow& operator=(IWindow&&) = delete;

    [[nodiscard]] virtual std::uint32_t getWindowId() const noexcept = 0;
    [[nodiscard]] virtual void* getPlatformWindowHandle() noexcept = 0;
    [[nodiscard]] virtual void* getNativeWindowHandle() noexcept = 0;
    [[nodiscard]] virtual void* getNativeDisplayHandle() noexcept = 0;

    [[nodiscard]] virtual Extent2D getLogicalSize() const noexcept = 0;
    [[nodiscard]] virtual Extent2D getPixelSize() const noexcept = 0;
    [[nodiscard]] virtual float getDisplayScale() const noexcept = 0;

protected:
    IWindow() = default;
};

}

template <>
inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::platform::WindowHints> = true;
