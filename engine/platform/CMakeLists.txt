find_package(SDL3 CONFIG REQUIRED)

add_library(suffer-platform STATIC)

target_sources(suffer-platform
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/platform/Input.h"
            "include/suffer/platform/IWindow.h"
            "include/suffer/platform/IPlatform.h"
    PRIVATE
        "src/Constants.h"
        "src/SDLWindow.h" "src/SDLWindow.cpp"
        "src/SDLPlatform.h" "src/SDLPlatform.cpp"
)

suffer_configure_module(suffer-platform
    ALIAS suffer::platform
    PUBLIC_DEPS
        suffer::core
    PRIVATE_DEPS
        SDL3::SDL3
)
