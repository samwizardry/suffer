add_executable(ez-to-use
    "src/main.cpp"
)

suffer_configure_app(ez-to-use
    DEPS
        suffer::core
        suffer::platform
        suffer::rhi-d3d12
        suffer::renderer
)
