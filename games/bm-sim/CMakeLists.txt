add_library(games-bm-sim STATIC)

target_sources(games-bm-sim
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/games/bm/sim/BombermanSim.h"
    PRIVATE
        "src/Constants.h"
        "src/BombermanSim.cpp"
)

suffer_configure_module(games-bm-sim
    ALIAS games::bm-sim
    PUBLIC_DEPS
        suffer::simulation
)