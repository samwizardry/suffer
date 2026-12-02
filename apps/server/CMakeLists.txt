add_executable(server
    "src/Server.cpp"
)

suffer_configure_app(server
    DEPS
        suffer::simulation
)