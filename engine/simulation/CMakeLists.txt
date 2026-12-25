find_package(EnTT CONFIG REQUIRED)

add_library(suffer-simulation STATIC)

target_sources(suffer-simulation
    PUBLIC
        FILE_SET public_simulation_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/simulation/Components.cppm"
            "include/suffer/simulation/ISimulation.cppm"
            "include/suffer/simulation/ServerHost.cppm"
            "include/suffer/simulation/Systems.cppm"
            "include/suffer/simulation/World.cppm"
    PRIVATE
        FILE_SET private_simulation_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
    PRIVATE
        "src/ServerHost.cpp"
        "src/Systems.cpp"
)

suffer_configure_module(suffer-simulation
    ALIAS suffer::simulation
    PUBLIC_DEPS
        suffer::core
        EnTT::EnTT
)

set_property(TARGET suffer-simulation PROPERTY CXX_MODULE_STD ON)
