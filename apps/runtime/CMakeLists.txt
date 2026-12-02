add_executable(runtime
    "src/Runtime.cpp"
)

suffer_configure_app(runtime
    DEPS
        suffer::client
)

if(SUFFER_RHI_OPENGL)
    target_link_libraries(runtime PRIVATE suffer::rhi-opengl)
    target_compile_definitions(runtime PRIVATE SUFFER_SUPPORTS_RHI_OPENGL=1)
endif()

#if(SUFFER_RHI_D3D11)
#    target_link_libraries(runtime PRIVATE suffer::rhi-d3d11)
#    target_compile_definitions(runtime PRIVATE SUFFER_SUPPORTS_RHI_D3D11=1)
#endif()