find_package(SDL3 CONFIG REQUIRED)

add_library(suffer-platform STATIC)

target_sources(suffer-platform
    PUBLIC
        FILE_SET public_platform_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/platform/Input.cppm"
            "include/suffer/platform/IWindow.cppm"
            "include/suffer/platform/IPlatform.cppm"
    PRIVATE
        FILE_SET private_platform_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
            "src/SDLWindow.cppm"
    PRIVATE
        "src/SDLPlatform.cpp"
)

suffer_configure_module(suffer-platform
    ALIAS suffer::platform
    PUBLIC_DEPS
        suffer::core
    PRIVATE_DEPS
        SDL3::SDL3
)

set_property(TARGET suffer-platform PROPERTY CXX_MODULE_STD ON)
