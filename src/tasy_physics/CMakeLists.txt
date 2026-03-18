cmake_minimum_required(VERSION 3.30)

project(tasy_physics)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)

    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options"
    )
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_utility"
    )
    FetchContent_Declare(
        tasy_ecs
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_ecs"
    )
    
    # TODO: Pull to function in cmake/fetch_physx.cmake
    # FIXME: WINDOWS ONLY
    # FIXME: x64 ONLY
    set(TASY_PHYSICS_PHYSX_PRESET vc17win64-cpu-only)
    set(TASY_PHYSICS_PHYSX_QUAD win.x86_64.vc143.md) # XXX: we need dynamic CRT!!! hence the md instead of mt
    FetchContent_Declare(
        PhysX
        GIT_REPOSITORY https://github.com/NVIDIA-Omniverse/PhysX.git
        GIT_TAG 107.3-physx-5.6.1
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SYSTEM
        SOURCE_DIR "physx-src"
        BINARY_DIR "physx-src/physx/compiler/${TASY_PHYSICS_PHYSX_PRESET}"
    )

    FetchContent_MakeAvailable(
        tasy_compile_options tasy_utility tasy_ecs
        PhysX
    )

    set(physx_source_dir "")
    set(physx_binary_dir "")
    FetchContent_GetProperties(
        PhysX
        SOURCE_DIR physx_source_dir
        BINARY_DIR physx_binary_dir
    )
    
    file(TO_NATIVE_PATH "${physx_source_dir}/packages" pm_packages_root)
    execute_process(
        COMMAND setx PM_PACKAGES_ROOT "${pm_packages_root}"
        COMMAND_ERROR_IS_FATAL ANY        
    )
    message(STATUS "Modified PM_PACKAGES_ROOT to '${pm_packages_root}'.")

    file(READ "${physx_source_dir}/physx/buildtools/presets/public/${TASY_PHYSICS_PHYSX_PRESET}.xml" physx_preset_content)
    # FIXME: We also need to modify if debug CRT on debug builds and release CRT on release builds.
    string(
        REGEX REPLACE
        "name=\"NV_USE_STATIC_WINCRT\" value=\"True\""
        "name=\"NV_USE_STATIC_WINCRT\" value=\"False\"" # XXX: we need dynamic CRT!!! hence the False instead of True
        physx_preset_content_output
        "${physx_preset_content}"
    )
    file(WRITE "${physx_source_dir}/physx/buildtools/presets/public/${TASY_PHYSICS_PHYSX_PRESET}.xml" "${physx_preset_content_output}")
    message(STATUS "Modified PhysX preset to use dynamic CRT. Please check the output for details.")
    # FIXME: WINDOWS ONLY
    file(TO_NATIVE_PATH "physx/generate_projects.bat" generate_projects_path)
    execute_process(
        COMMAND ${generate_projects_path} ${TASY_PHYSICS_PHYSX_PRESET}
        WORKING_DIRECTORY ${physx_source_dir}
        COMMAND_ERROR_IS_FATAL ANY
    )
    if (NOT EXISTS ${physx_binary_dir})
        message(FATAL_ERROR "Failed to generate PhysX projects. Please check the output for errors.")
    endif()
    
    set(
        physx_build_types 
        debug
        release
        # checked
        # profile
    )
    foreach (build_type IN ITEMS ${physx_build_types})
        set(physx_config_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/${build_type}")

        file(GLOB physx_config_output_directory_entries ${physx_config_output_directory}/PhysX_*)
        list(LENGTH physx_config_output_directory_entries physx_config_output_directory_entries_len)
        if (
            # TRUE OR
            ${physx_config_output_directory_entries_len} EQUAL 0
        )
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target PhysX
                WORKING_DIRECTORY "${physx_binary_dir}"
                COMMAND_ERROR_IS_FATAL ANY
            )
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target PhysXCommon
                WORKING_DIRECTORY "${physx_binary_dir}"
                COMMAND_ERROR_IS_FATAL ANY
            )
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target PhysXFoundation
                WORKING_DIRECTORY "${physx_binary_dir}"
                COMMAND_ERROR_IS_FATAL ANY
            )
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target PhysXExtensions
                WORKING_DIRECTORY "${physx_binary_dir}"
                COMMAND_ERROR_IS_FATAL ANY
            )
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target PhysXPvdSDK
                WORKING_DIRECTORY "${physx_binary_dir}"
                COMMAND_ERROR_IS_FATAL ANY
            )
        endif()
    endforeach()


    add_library(${PROJECT_NAME})
    target_compile_definitions(
        ${PROJECT_NAME}
        PUBLIC
        $<IF:$<CONFIG:Debug>,_DEBUG,NDEBUG>
    )

    set(physx_output_directory "")
    set(tasy_physics_physx_architecture "")
    if (${CMAKE_SIZEOF_VOID_P} EQUAL 8)
        set(tasy_physics_physx_architecture "64")
    elseif (${CMAKE_SIZEOF_VOID_P} EQUAL 4)
        set(tasy_physics_physx_architecture "86")
    else()
        message(WARNING "Unknown architecture, defaulting to 64. Please set tasy_physics_physx_architecture to the correct value for your architecture.")
        set(tasy_physics_physx_architecture "64")
    endif()


    cmake_policy(SET CMP0091 NEW)
    get_property(generator_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
    # XXX: we need dynamic CRT!!! hence MultiThreaded[Debug]DLL instead of MultiThreaded[Debug] and the corresponding output directories
    if (${generator_is_multi_config})
        message(STATUS "Multi-config generator detected, setting MSVC runtime library to MultiThreaded$<$<CONFIG:Debug>:Debug>")
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL" CACHE STRING "MSVC runtime library" FORCE)
        set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/$<IF:$<CONFIG:Debug>,debug,release>")
    else()
        if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
            message(STATUS "Single-config generator detected, setting MSVC runtime library to MultiThreadedDebug")
            set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDebugDLL" CACHE STRING "MSVC runtime library" FORCE)
            set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/debug")
        else()
            message(STATUS "Single-config generator detected, setting MSVC runtime library to MultiThreaded")
            set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL" CACHE STRING "MSVC runtime library" FORCE)
            set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/release")
        endif()
    endif()

    target_link_directories(
        ${PROJECT_NAME}
        PUBLIC
        "${physx_output_directory}"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options PUBLIC tasy_utility tasy_ecs)
    target_link_libraries(
        ${PROJECT_NAME}
        LINK_PRIVATE
            "PhysXCommon_${tasy_physics_physx_architecture}"
            "PhysX_${tasy_physics_physx_architecture}"
            "PhysXFoundation_${tasy_physics_physx_architecture}"
            "PhysXExtensions_static_${tasy_physics_physx_architecture}"
            "PhysXPvdSDK_static_${tasy_physics_physx_architecture}"

            # pthread
            # dl
    )

    target_include_directories(
        ${PROJECT_NAME}
        SYSTEM
        PUBLIC
        ${physx_source_dir}/physx/include
    )

    target_sources(${PROJECT_NAME}
        PRIVATE
            backend/tasy_physics_engine.cpp
            frontend/tasy_physics_system.cpp
            frontend/tasy_physics_api.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                backend/tasy_physics_engine.hpp
                backend/components/tasy_physics_actor.hpp
                frontend/components/tasy_physics_colliders.hpp
                frontend/components/tasy_physics_collision_data.hpp
                frontend/components/tasy_physics_rigidbodies.hpp
                frontend/components/tasy_physics_sensors.hpp
                frontend/types/tasy_physics_force_modes.hpp
                frontend/types/tasy_physics_geometries.hpp
                frontend/world/tasy_physics_debug_data.hpp
                frontend/world/tasy_physics_worlds.hpp
                frontend/world/commands/tasy_physics_cmd_components.hpp
                frontend/world/commands/tasy_physics_cmd_forces.hpp
                frontend/world/commands/tasy_physics_cmd_changes.hpp
                frontend/tasy_physics_system.hpp
                frontend/tasy_physics_api.hpp
    )

    if (WIN32)
        add_custom_command(
            TARGET ${PROJECT_NAME}
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${physx_output_directory}/PhysXCommon_${tasy_physics_physx_architecture}.dll"
                "${physx_output_directory}/PhysX_${tasy_physics_physx_architecture}.dll"
                "${physx_output_directory}/PhysXFoundation_${tasy_physics_physx_architecture}.dll"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
                # $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copying PhysX DLLs to output directory"
            USES_TERMINAL
        )
        add_custom_command(
            TARGET ${PROJECT_NAME}
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${physx_output_directory}/PhysXCommon_${tasy_physics_physx_architecture}.pdb"
                "${physx_output_directory}/PhysX_${tasy_physics_physx_architecture}.pdb"
                "${physx_output_directory}/PhysXFoundation_${tasy_physics_physx_architecture}.pdb"
                "${physx_output_directory}/PhysXExtensions_static_${tasy_physics_physx_architecture}.pdb"
                "${physx_output_directory}/PhysXPvdSDK_static_${tasy_physics_physx_architecture}.pdb"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
                # $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copying PhysX PDBs to output directory"
            USES_TERMINAL
        )
    endif()