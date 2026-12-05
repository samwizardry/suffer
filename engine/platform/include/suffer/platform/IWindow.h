#pragma once

// std
#include <cstdint>
#include <memory>
#include <string>

// third party
#include <suffer/core/Core.h>

// current target
#include "suffer/platform/IGLContext.h"

namespace suffer::platform {

enum class WindowHints : uint8_t
{
    None = 0,
    Resizable = 1 << 0
};

enum class GraphicsAPIHint : uint8_t
{
    OpenGL = 1,
    D3D11 = 2,
    D3D12 = 3,
    Vulkan = 4
};

struct WindowDesc
{
    std::string Title = "Suffer";
    std::uint32_t Width = 1280;
    std::uint32_t Height = 720;
    WindowHints WindowHints = WindowHints::None;
    GraphicsAPIHint GraphicsAPIHint = GraphicsAPIHint::OpenGL;
};

struct WindowHandle
{
    void* PlatformWindow = nullptr;
    void* NativeDisplay = nullptr;
    void* NativeWindow = nullptr;
};

class IWindow {
public:
    virtual ~IWindow() = default;
    IWindow(const IWindow&) = delete;
    IWindow& operator=(const IWindow&) = delete;
    IWindow(IWindow&&) = delete;
    IWindow& operator=(IWindow&&) = delete;

    [[nodiscard]] virtual const WindowHandle& GetWindowHandle() const noexcept = 0;
    [[nodiscard]] virtual IGLContext* GetGLContext() noexcept = 0;

    [[nodiscard]] virtual bool ShouldClose() const noexcept = 0;

protected:
    IWindow() = default;
};

}

template <>
inline constexpr bool suffer::core::EnableBitmaskOperators<suffer::platform::WindowHints> = true;
