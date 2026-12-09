add_executable(runtime
    "src/Runtime.cpp"
)

suffer_configure_app(runtime
    DEPS
        suffer::client
)

if(SUFFER_WITH_D3D12)
    target_link_libraries(runtime PRIVATE suffer::rhi-d3d12)
endif()
