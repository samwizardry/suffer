#pragma once

// std
#include <cstdint>
#include <variant>

namespace suffer::platform {

struct WindowCloseEvent
{
    uint32_t WindowId = 0;
};

struct WindowResizeEvent
{
    uint32_t WindowId = 0;
    uint32_t Width = 0;
    uint32_t Height = 0;
};

struct WindowMinimizedEvent
{
    uint32_t WindowId = 0;
    bool Minimized = false;
};

struct WindowFocusEvent
{
    uint32_t WindowId = 0;
    bool Focused = false;
};

using PlatformEvent = std::variant<
    WindowCloseEvent,
    WindowResizeEvent,
    WindowMinimizedEvent,
    WindowFocusEvent>;

}
