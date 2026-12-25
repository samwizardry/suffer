add_executable(runtime)

target_sources(runtime
    PRIVATE
        FILE_SET private_client_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
    PRIVATE
        "src/Runtime.cpp"
)

suffer_configure_app(runtime
    DEPS
        suffer::client
        ${SUFFER_ACTIVE_GAME_TARGET}
)

target_compile_definitions(runtime PRIVATE
    ${SUFFER_ACTIVE_GAME_DEFINE}
)

if(SUFFER_WITH_D3D12)
    target_link_libraries(runtime PRIVATE suffer::rhi-d3d12)
endif()

set_property(TARGET runtime PROPERTY CXX_MODULE_STD ON)
