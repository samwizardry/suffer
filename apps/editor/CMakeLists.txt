add_executable(editor
    "src/Editor.cpp"
)

suffer_configure_app(editor
    DEPS
        suffer::client
)

if(SUFFER_WITH_OPENGL)
    target_link_libraries(editor PRIVATE suffer::rhi-opengl)
endif()

if(SUFFER_WITH_D3D11)
    target_link_libraries(editor PRIVATE suffer::rhi-d3d11)
endif()
