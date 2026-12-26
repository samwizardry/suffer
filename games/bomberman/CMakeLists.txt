add_library(suffer-game-bomberman STATIC)

target_sources(suffer-game-bomberman
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/games/bomberman/Game.h"
    PRIVATE
        "src/Constants.h"
        "src/CameraController.h"
        "src/CameraController.cpp"
        "src/Game.cpp"
)

suffer_configure_module(suffer-game-bomberman
    ALIAS games::bomberman
    PUBLIC_DEPS
        suffer::client
)
