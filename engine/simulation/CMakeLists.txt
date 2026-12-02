add_library(suffer-simulation STATIC
    "include/suffer/simulation/ISimulation.h"
    "include/suffer/simulation/ServerHost.h"
    "src/ServerHost.cpp"
  )

suffer_configure_module(suffer-simulation
    ALIAS suffer::simulation
    PUBLIC_DEPS
        suffer::core
)