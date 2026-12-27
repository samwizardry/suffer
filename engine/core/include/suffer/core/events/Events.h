#pragma once

// std
#include <cstdint>

namespace suffer::core {

//------------------------------------------------------------------------------
// Window Events
//------------------------------------------------------------------------------

struct WindowCloseEvent
{
    std::uint32_t windowId{ 0 };
};

struct WindowResizeEvent
{
    std::uint32_t windowId{ 0 };
    std::uint32_t width{ 0 };
    std::uint32_t height{ 0 };
};

struct WindowMinimizedEvent
{
    std::uint32_t windowId{ 0 };
    bool minimized{ false };
};

struct WindowFocusEvent
{
    std::uint32_t windowId{ 0 };
    bool focused{ false };
};

struct WindowDisplayScaleChangedEvent
{
    std::uint32_t windowId{ 0 };
    float scale{ 1.0f };
};

//------------------------------------------------------------------------------
// Render Device Events
//------------------------------------------------------------------------------

struct SwapChainResizeEvent
{
    std::uint32_t width{ 0 };
    std::uint32_t height{ 0 };
};

}
