add_executable(editor
    "src/Editor.cpp"
)

suffer_configure_app(editor
    DEPS
        suffer::client
)

if(SUFFER_RHI_OPENGL)
    target_link_libraries(editor PRIVATE suffer::rhi-opengl)
    target_compile_definitions(editor PRIVATE SUFFER_SUPPORTS_RHI_OPENGL=1)
endif()

#if(SUFFER_RHI_D3D11)
#    target_link_libraries(editor PRIVATE suffer::rhi-d3d11)
#    target_compile_definitions(editor PRIVATE SUFFER_SUPPORTS_RHI_D3D11=1)
#endif()