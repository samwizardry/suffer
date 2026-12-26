find_package(EnTT CONFIG REQUIRED)

add_library(suffer-simulation STATIC)

target_sources(suffer-simulation
    PUBLIC
        "include/suffer/simulation/Components.h"
        "include/suffer/simulation/ISimulation.h"
        "include/suffer/simulation/ServerHost.h"
        "include/suffer/simulation/Systems.h"
        "include/suffer/simulation/World.h"
    PRIVATE
        "src/Constants.h"
        "src/ServerHost.cpp"
        "src/Systems.cpp"
        "src/World.cpp"
)

suffer_configure_module(suffer-simulation
    ALIAS suffer::simulation
    PUBLIC_DEPS
        suffer::core
        EnTT::EnTT
)
