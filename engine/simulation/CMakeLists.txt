add_library(suffer-simulation STATIC
    "include/suffer/simulation/ISimulation.h"
    "include/suffer/simulation/ServerHost.h"
    "src/ServerHost.cpp"
   "src/Constants.h" "src/pch.h")

suffer_configure_module(suffer-simulation
    ALIAS suffer::simulation
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
)
