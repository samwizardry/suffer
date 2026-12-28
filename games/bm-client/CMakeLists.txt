add_library(games-bm-client STATIC)

target_sources(games-bm-client
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/games/bm/client/Game.h"
    PRIVATE
        "src/Constants.h"
        "src/CameraController.h"
        "src/CameraController.cpp"
        "src/Game.cpp"
)

suffer_configure_module(games-bm-client
    ALIAS games::bm-client
    PUBLIC_DEPS
        games::bm-sim
        suffer::client
)
