function(suffer_apply_common_settings target_name)
    target_compile_features(${target_name} PUBLIC cxx_std_23)
    set_target_properties(${target_name} PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
    )

    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    if(WIN32)
        target_compile_definitions(${target_name} PRIVATE
            WIN32_LEAN_AND_MEAN
            NOMINMAX
        )
    endif()

    if(SUFFER_ENABLE_CLANG_TIDY AND SUFFER_CLANG_TIDY_EXE)
        set(clang_tidy_cmd
            "${SUFFER_CLANG_TIDY_EXE}"
            "--config-file=${CMAKE_SOURCE_DIR}/.clang-tidy"
        )
        if(MSVC)
            list(APPEND clang_tidy_cmd
                "--extra-arg=/std:c++latest"
                "--extra-arg=-Wno-unused-command-line-argument"
            )
        endif()
        set_target_properties(${target_name} PROPERTIES
            CXX_CLANG_TIDY "${clang_tidy_cmd}"
        )
    endif()
endfunction()

function(suffer_configure_module target_name)
    cmake_parse_arguments(ARG "" "ALIAS" "PUBLIC_DEPS;PRIVATE_DEPS" ${ARGN})

    if(ARG_ALIAS)
        add_library(${ARG_ALIAS} ALIAS ${target_name})
    endif()

    suffer_apply_common_settings(${target_name})

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_include_directories(${target_name}
            PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
        )
    endif()

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src")
        target_include_directories(${target_name}
            PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
        )
    endif()

    if(ARG_PUBLIC_DEPS)
        target_link_libraries(${target_name} PUBLIC ${ARG_PUBLIC_DEPS})
    endif()

    if(ARG_PRIVATE_DEPS)
        target_link_libraries(${target_name} PRIVATE ${ARG_PRIVATE_DEPS})
    endif()
endfunction()

function(suffer_configure_app target_name)
    cmake_parse_arguments(ARG "WITH_D3D12" "" "DEPS" ${ARGN})

    suffer_apply_common_settings(${target_name})
    suffer_copy_tracy_dll(${target_name})

    if(ARG_DEPS)
        target_link_libraries(${target_name} PRIVATE ${ARG_DEPS})
    endif()

    if(MSVC)
        target_sources(${target_name} PRIVATE "${CMAKE_SOURCE_DIR}/cmake/SegmentHeap.manifest")
    endif()

    if(ARG_WITH_D3D12 AND WIN32 AND TARGET Microsoft::DirectX12-Core)
        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target_name}>/D3D12"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_PROPERTY:Microsoft::DirectX12-Core,IMPORTED_LOCATION_RELEASE>"
                "$<TARGET_FILE_DIR:${target_name}>/D3D12/"
            COMMAND "$<$<CONFIG:Debug,RelWithDebInfo>:${CMAKE_COMMAND};-E;copy_if_different;$<TARGET_PROPERTY:Microsoft::DirectX12-Layers,IMPORTED_LOCATION_DEBUG>;$<TARGET_FILE_DIR:${target_name}>/D3D12/>"
            COMMAND_EXPAND_LISTS
        )
    endif()
endfunction()

function(suffer_configure_test target_name)
    cmake_parse_arguments(ARG "" "" "DEPS" ${ARGN})

    suffer_apply_common_settings(${target_name})

    target_link_libraries(${target_name} PRIVATE
        Catch2::Catch2WithMain
        ${ARG_DEPS}
    )

    suffer_copy_tracy_dll(${target_name})
    catch_discover_tests(${target_name})
endfunction()

function(suffer_copy_tracy_dll target_name)
    if(WIN32 AND SUFFER_ENABLE_TRACY AND TARGET Tracy::TracyClient)
        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:Tracy::TracyClient>"
                "$<TARGET_FILE_DIR:${target_name}>/"
        )
    endif()
endfunction()
