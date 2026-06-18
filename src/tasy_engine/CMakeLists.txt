cmake_minimum_required(VERSION 3.30)

project(tasy_engine)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)

    include(FetchContent)
    FetchContent_Declare(tasy_audio SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_audio)
    FetchContent_Declare(tasy_compile_options SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    FetchContent_Declare(tasy_ecs SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_ecs)
    FetchContent_Declare(tasy_input SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_input)
    FetchContent_Declare(tasy_rendering SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_rendering)
    FetchContent_Declare(tasy_utility SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    FetchContent_Declare(tasy_physics SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_physics)
    FetchContent_Declare(tasy_component SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_component)
    FetchContent_Declare(tasy_scripting SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_scripting)

    FetchContent_MakeAvailable(
        tasy_compile_options # Tier 1 dependency: all other modules depend on this
        tasy_utility tasy_component # Tier 2 dependencies: depend on compile options, but not on each other 
        tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting # Tier 3 dependencies: depend on tier 1 and 2, but not on each other
        tasy_audio
    )

    # message(STATUS "[DEBUG] CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")
    add_executable(${PROJECT_NAME})
    set_target_properties(
        ${PROJECT_NAME}
        PROPERTIES
            ENABLE_EXPORTS TRUE
            # CMAKE_DEBUG_POSTFIX only auto-initializes this property for non-executable
            # targets, so the executable needs it set explicitly to get tasy_engine_d.exe.
            DEBUG_POSTFIX "${CMAKE_DEBUG_POSTFIX}"
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE TASY_API_EXPORT=true)

    # Hide the console window in Release builds. ENTRY:mainCRTStartup is needed
    # because the exe uses main() but SUBSYSTEM:WINDOWS expects WinMain().
    if (MSVC)
        target_link_options(${PROJECT_NAME} PRIVATE
            "$<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>"
            "$<$<CONFIG:Release>:/ENTRY:mainCRTStartup>"
        )
    elseif(WIN32)
        target_link_options(${PROJECT_NAME} PRIVATE
            "$<$<CONFIG:Release>:-mwindows>"
        )
    endif()

    set_target_properties(
        tasy_utility tasy_component tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting tasy_audio
        PROPERTIES
            FOLDER "TasyEngineTargets"
    )
    # We link them in the order of their tiers to ensure that dependencies are correctly resolved.
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_compile_options) # link transitively
    target_link_libraries(
        ${PROJECT_NAME}
        PUBLIC
        tasy_utility tasy_component
        tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting
        tasy_audio
    )

    target_sources(${PROJECT_NAME} 
        PRIVATE
            main.cpp
            tasy_engine.cpp
            tasy_binding.cpp
            tasy_game_api.cpp
            tasy_lua_user.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_engine.hpp
                tasy_api.hpp
                tasy_bundle.hpp
                tasy_binding.hpp
                tasy_game_api.hpp
                tasy_lua_user.hpp
    )

    if(MSVC)
        target_compile_options(tasy_engine PUBLIC /bigobj)
    endif()

    
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tasy_engine_base_assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}
        CONFIGURATIONS Debug
        COMPONENT engine_assets
    )
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tasy_engine_base_assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}
        CONFIGURATIONS Release
        COMPONENT engine_assets
    )

    add_custom_command(
        TARGET tasy_engine
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component engine_assets
        COMMENT "Installing engine base assets folder"
        USES_TERMINAL
    )

    # When ASan is enabled (Debug builds, see tasy_compile_options), the exe/DLLs depend on
    # the ASan dynamic runtime DLL that ships with the MSVC toolchain. It isn't on PATH by
    # default outside a Developer Command Prompt, so copy it next to tasy_engine.exe.
    if (MSVC)
        get_filename_component(_tasy_msvc_bin_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
        # Copy both the release and debug ASan dynamic runtimes: which one is actually
        # needed depends on the /MD vs /MDd CRT linkage of each ASan-instrumented module
        # (the engine and the game DLL aren't guaranteed to pick the same one).
        foreach(_tasy_asan_variant "clang_rt.asan_dynamic-x86_64.dll" "clang_rt.asan_dbg_dynamic-x86_64.dll")
            set(_tasy_asan_runtime_dll "${_tasy_msvc_bin_dir}/${_tasy_asan_variant}")
            if (EXISTS "${_tasy_asan_runtime_dll}")
                add_custom_command(
                    TARGET tasy_engine
                    POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${_tasy_asan_runtime_dll}"
                        "$<TARGET_FILE_DIR:tasy_engine>"
                    COMMENT "Copying AddressSanitizer runtime DLL: ${_tasy_asan_variant}"
                    USES_TERMINAL
                )
            endif()
        endforeach()
        unset(_tasy_msvc_bin_dir)
        unset(_tasy_asan_runtime_dll)
        unset(_tasy_asan_variant)
    endif()

    file(GENERATE
        OUTPUT "${TASY_SOURCE_DIRECTORY}/sdk/cmake/ECStasyConfig.cmake"
        CONTENT
        "# Auto-generated by ECStasy CMake — do not edit. Re-run cmake --preset msvc-x64 to regenerate.
        if(TARGET ECStasy::tasy_engine)
            return()
        endif()

        add_library(ECStasy::tasy_engine SHARED IMPORTED GLOBAL)
        set_target_properties(ECStasy::tasy_engine PROPERTIES
            IMPORTED_CONFIGURATIONS       \"DEBUG;RELEASE\"
            IMPORTED_IMPLIB_DEBUG         \"${CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG}/tasy_engine${CMAKE_DEBUG_POSTFIX}.lib\"
            IMPORTED_IMPLIB_RELEASE       \"${CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE}/tasy_engine.lib\"
            IMPORTED_LOCATION_DEBUG       \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}/tasy_engine${CMAKE_DEBUG_POSTFIX}.exe\"
            IMPORTED_LOCATION_RELEASE     \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}/tasy_engine.exe\"
            INTERFACE_COMPILE_FEATURES    \"cxx_std_20\"
            INTERFACE_COMPILE_DEFINITIONS \"TASY_API_IMPORT=true\"
            INTERFACE_INCLUDE_DIRECTORIES \"$<TARGET_PROPERTY:tasy_engine,INTERFACE_INCLUDE_DIRECTORIES>\"
        )
        set_target_properties(ECStasy::tasy_engine PROPERTIES
            INTERFACE_LINK_LIBRARIES_DEBUG   \"${CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG}/lua-5.4.4_d.lib\"
            INTERFACE_LINK_LIBRARIES_RELEASE \"${CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE}/lua-5.4.4.lib\"
        )
        "
    )