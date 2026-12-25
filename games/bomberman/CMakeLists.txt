add_library(suffer-game-bomberman STATIC)

target_sources(suffer-game-bomberman
    PUBLIC
        FILE_SET public_client_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/games/bomberman/Game.cppm"
    PRIVATE
        FILE_SET private_client_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
            "src/CameraController.cppm"
    PRIVATE
        "src/Game.cpp"
)

suffer_configure_module(suffer-game-bomberman
    ALIAS games::bomberman
    PUBLIC_DEPS
        suffer::client
)

set_property(TARGET suffer-game-bomberman PROPERTY CXX_MODULE_STD ON)
