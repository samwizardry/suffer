add_executable(ez-to-use
    "src/main.cpp"
)

suffer_configure_app(ez-to-use
    DEPS
        suffer::core
        suffer::platform
        suffer::rhi-opengl
)

if(SUFFER_RHI_OPENGL)
    target_link_libraries(ez-to-use PRIVATE suffer::rhi-opengl)
    target_compile_definitions(ez-to-use PRIVATE SUFFER_SUPPORTS_RHI_OPENGL=1)
endif()
