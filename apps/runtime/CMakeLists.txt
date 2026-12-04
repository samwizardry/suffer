add_executable(runtime
    "src/Runtime.cpp"
)

suffer_configure_app(runtime
    DEPS
        suffer::client
)

if(SUFFER_WITH_OPENGL)
    target_link_libraries(runtime PRIVATE suffer::rhi-opengl)
endif()

if(SUFFER_WITH_D3D11)
    target_link_libraries(runtime PRIVATE suffer::rhi-d3d11)
endif()
