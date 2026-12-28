add_executable(runtime)

target_sources(runtime
    PRIVATE
        "src/Constants.h"
        "src/Runtime.cpp"
)

set(runtime_app_flags)
if(SUFFER_WITH_D3D12)
    list(APPEND runtime_app_flags WITH_D3D12)
endif()

suffer_configure_app(runtime
    ${runtime_app_flags}
    DEPS
        suffer::client
        ${SUFFER_ACTIVE_GAME_CLIENT_TARGET}
)

target_compile_definitions(runtime PRIVATE
    ${SUFFER_ACTIVE_GAME_DEFINE}
)

if(SUFFER_WITH_D3D12)
    target_link_libraries(runtime PRIVATE suffer::rhi-d3d12)
endif()

add_custom_command(TARGET runtime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:runtime>/shaders"
)
