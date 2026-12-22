add_library(suffer-game-bomberman STATIC
    "include/games/bomberman/Game.h"
    "src/Game.cpp"
 "src/Constants.h")

suffer_configure_module(suffer-game-bomberman
    ALIAS games::bomberman
    PUBLIC_DEPS
        suffer::client
)