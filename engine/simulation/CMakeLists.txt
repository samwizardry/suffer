find_package(EnTT CONFIG REQUIRED)

add_library(suffer-simulation STATIC
    "src/Constants.h" "src/pch.h"
    "include/suffer/simulation/ISimulation.h"
    "include/suffer/simulation/ServerHost.h" "src/ServerHost.cpp"
    "include/suffer/simulation/Components.h"
    "include/suffer/simulation/World.h" 
 "include/suffer/simulation/Systems.h" "src/Systems.cpp")

suffer_configure_module(suffer-simulation
    ALIAS suffer::simulation
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        EnTT::EnTT
)
