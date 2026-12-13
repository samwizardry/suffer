find_package(SDL3 CONFIG REQUIRED)

add_library(suffer-platform STATIC
    "include/suffer/platform/IWindow.h"
    "src/SDLWindow.cpp"
    "src/pch.h" "include/suffer/platform/IGLContext.h"
    "src/GLContext.h" "src/GLContext.cpp"
    "include/suffer/platform/IPlatform.h"
    "src/SDLPlatform.h" "src/SDLPlatform.cpp"
    "src/SDLWindow.h"
    "src/Constants.h"
    "include/suffer/platform/Input.h" "include/suffer/platform/Events.h")

suffer_configure_module(suffer-platform
    ALIAS suffer::platform
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
    PRIVATE_DEPS
        SDL3::SDL3
)