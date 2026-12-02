add_library(suffer-client STATIC
    "include/suffer/client/ClientHost.h"
    "src/ClientHost.cpp"
)

suffer_configure_module(suffer-client
    ALIAS suffer::client
    PUBLIC_DEPS
        suffer::core
        suffer::simulation
        suffer::platform
        suffer::rhi
)