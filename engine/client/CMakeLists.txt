add_library(suffer-client STATIC)

target_sources(suffer-client
    PUBLIC
        FILE_SET public_client_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/client/ClientContext.cppm"
            "include/suffer/client/ClientHost.cppm"
            "include/suffer/client/IApplication.cppm"
    PRIVATE
        FILE_SET private_client_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
            "src/Systems.cppm"
    PRIVATE
        "src/ClientHost.cpp"
)

suffer_configure_module(suffer-client
    ALIAS suffer::client
    PUBLIC_DEPS
        suffer::core
        suffer::simulation
        suffer::platform
        suffer::rhi
        suffer::renderer
)

set_property(TARGET suffer-client PROPERTY CXX_MODULE_STD ON)
