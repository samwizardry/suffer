add_executable(editor
    "src/Editor.cpp"
)

suffer_configure_app(editor
    DEPS
        suffer::client
)

if(SUFFER_WITH_D3D12)
    target_link_libraries(editor PRIVATE suffer::rhi-d3d12)
endif()
