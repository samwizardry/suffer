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

    if(SUFFER_ENABLE_CLANG_TIDY)
        find_program(SUFFER_CLANG_TIDY_EXE NAMES clang-tidy)
        if(NOT SUFFER_CLANG_TIDY_EXE)
            message(FATAL_ERROR "SUFFER_ENABLE_CLANG_TIDY=ON, but clang-tidy was not found")
        endif()
        set_target_properties(${target_name} PROPERTIES
            CXX_CLANG_TIDY "${SUFFER_CLANG_TIDY_EXE}"
        )
    endif()
endfunction()

function(suffer_configure_module target_name)
    cmake_parse_arguments(ARG "" "ALIAS;PCH" "PUBLIC_DEPS;PRIVATE_DEPS" ${ARGN})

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

    if(ARG_PCH)
        suffer_apply_pch(${target_name} "${ARG_PCH}")
    endif()
endfunction()

function(suffer_configure_app target_name)
    cmake_parse_arguments(ARG "" "PCH" "DEPS" ${ARGN})

    suffer_apply_common_settings(${target_name})

    if(ARG_DEPS)
        target_link_libraries(${target_name} PRIVATE ${ARG_DEPS})
    endif()

    if(ARG_PCH)
        suffer_apply_pch(${target_name} "${ARG_PCH}")
    endif()

    if(MSVC)
        target_sources(${target_name} PRIVATE "${CMAKE_SOURCE_DIR}/cmake/SegmentHeap.manifest")
    endif()

    if(WIN32 AND TARGET Microsoft::DirectX12-Core)
        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target_name}>/D3D12"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_PROPERTY:Microsoft::DirectX12-Core,IMPORTED_LOCATION_RELEASE>"
                "$<TARGET_FILE_DIR:${target_name}>/D3D12/"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_PROPERTY:Microsoft::DirectX12-Layers,IMPORTED_LOCATION_DEBUG>"
                "$<TARGET_FILE_DIR:${target_name}>/D3D12/"
        )
    endif()
endfunction()

function(suffer_apply_pch target_name pch_file)
    if(NOT IS_ABSOLUTE "${pch_file}")
        set(pch_file "${CMAKE_CURRENT_SOURCE_DIR}/${pch_file}")
    endif()

    if(NOT EXISTS "${pch_file}")
        message(FATAL_ERROR "PCH file not found for target '${target_name}': ${pch_file}")
    endif()

    target_precompile_headers(${target_name} PRIVATE "${pch_file}")
endfunction()

function(suffer_configure_test target_name)
    cmake_parse_arguments(ARG "" "" "DEPS" ${ARGN})
    target_compile_features(${target_name} PUBLIC cxx_std_23)
    set_target_properties(${target_name} PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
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
    target_link_libraries(${target_name} PRIVATE
        Catch2::Catch2WithMain
        ${ARG_DEPS}
    )
    catch_discover_tests(${target_name})
endfunction()
