#pragma once

// std
#include <cstdint>

namespace suffer::core {

struct WindowCloseEvent
{
    uint32_t windowId = 0;
};

struct WindowResizeEvent
{
    uint32_t windowId = 0;
    uint32_t width = 0;
    uint32_t height = 0;
};

struct WindowMinimizedEvent
{
    uint32_t windowId = 0;
    bool minimized = false;
};

struct WindowFocusEvent
{
    uint32_t windowId = 0;
    bool focused = false;
};

}
