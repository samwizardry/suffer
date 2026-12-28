add_executable(server)

target_sources(server
    PRIVATE
        "src/Server.cpp"
)

suffer_configure_app(server
    DEPS
        suffer::simulation
        ${SUFFER_ACTIVE_GAME_SIMULATION_TARGET}
)

target_compile_definitions(server PRIVATE
    ${SUFFER_ACTIVE_GAME_DEFINE}
)