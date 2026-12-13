find_package(SDL3 CONFIG REQUIRED)

add_library(suffer-platform STATIC
    "src/pch.h"
    "src/Constants.h"
    "include/suffer/platform/IWindow.h"
    "include/suffer/platform/IPlatform.h"
    "include/suffer/platform/Input.h"
    "src/SDLWindow.h" "src/SDLWindow.cpp"
    "src/SDLPlatform.h" "src/SDLPlatform.cpp"
)

suffer_configure_module(suffer-platform
    ALIAS suffer::platform
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
    PRIVATE_DEPS
        SDL3::SDL3
)