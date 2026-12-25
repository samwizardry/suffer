module;

export module suffer.core.events;

import std;

export namespace suffer::core {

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

//------------------------------------------------------------------------------
// Render Device Events
//------------------------------------------------------------------------------

struct SwapChainResizeEvent
{
    std::uint32_t width{ 0 };
    std::uint32_t height{ 0 };
};

}
