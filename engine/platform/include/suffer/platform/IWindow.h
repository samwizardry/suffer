#pragma once

// std
#include <cstdint>
#include <memory>
#include <string>

// deps
#include <suffer/core/Core.h>

// target
#include "IGLContext.h"

namespace suffer::platform {

enum class WindowHints : uint8_t
{
    None = 0,
    Resizable = 1 << 0
};

enum class GraphicsAPIHint : uint8_t
{
    None = 0,
    OpenGL = 1,
    D3D11 = 2,
    D3D12 = 3,
    Vulkan = 4
};

struct WindowDesc
{
    std::string title = "Suffer";
    std::uint32_t width = 1280;
    std::uint32_t height = 720;
    WindowHints windowHints = WindowHints::None;
    GraphicsAPIHint graphicsAPIHint = GraphicsAPIHint::None;
};

class IWindow {
public:
    virtual ~IWindow() = default;
    IWindow(const IWindow&) = delete;
    IWindow& operator=(const IWindow&) = delete;
    IWindow(IWindow&&) = delete;
    IWindow& operator=(IWindow&&) = delete;

    [[nodiscard]] virtual uint32_t getWindowId() const noexcept = 0;
    [[nodiscard]] virtual void* getPlatformWindowHandle() noexcept = 0;
    [[nodiscard]] virtual void* getNativeWindowHandle() noexcept = 0;
    [[nodiscard]] virtual void* getNativeDisplayHandle() noexcept = 0;

    [[nodiscard]] virtual bool shouldClose() const noexcept = 0;

    [[nodiscard]] virtual IGLContext* getGLContext() noexcept = 0;

protected:
    IWindow() = default;
};

}

template <>
inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::platform::WindowHints> = true;
