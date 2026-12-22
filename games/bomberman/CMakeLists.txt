add_library(suffer-game-bomberman STATIC
    "src/Constants.h"
    "include/games/bomberman/Game.h" "src/Game.cpp"
    "src/CameraController.h" "src/CameraController.cpp"
)

suffer_configure_module(suffer-game-bomberman
    ALIAS games::bomberman
    PUBLIC_DEPS
        suffer::client
)