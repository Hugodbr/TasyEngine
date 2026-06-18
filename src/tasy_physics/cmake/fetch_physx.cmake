include(CMakeParseArguments)
include(FetchContent)

function(tasy_get_physx_platform out_physx_platform)
    if (${CMAKE_SIZEOF_VOID_P} EQUAL 8)
        set(${out_physx_platform} "win64" PARENT_SCOPE)
    elseif(${CMAKE_SIZEOF_VOID_P} EQUAL 4)
        set(${out_physx_platform} "win32" PARENT_SCOPE)
    else()
        message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SIZEOF_VOID_P}-bit")
    endif()
endfunction(tasy_get_physx_platform)

function(tasy_get_physx_architecture out_physx_architecture)
    if (${CMAKE_SIZEOF_VOID_P} EQUAL 8)
        set(${out_physx_architecture} "x86_64" PARENT_SCOPE)
    elseif(${CMAKE_SIZEOF_VOID_P} EQUAL 4)
        set(${out_physx_architecture} "x86" PARENT_SCOPE)
    else()
        message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SIZEOF_VOID_P}-bit")
    endif()    
endfunction()



function(tasy_get_physx_quad out_physx_quad)
    set(tasy_physics_physx_architecture "")
    tasy_get_physx_architecture(tasy_physics_physx_architecture)

    set(tasy_physics_physx_crt "md")
    set(${out_physx_quad} "win.${tasy_physics_physx_architecture}.vc143.${tasy_physics_physx_crt}" PARENT_SCOPE)
endfunction(tasy_get_physx_quad)


function(tasy_get_physx_preset out_physx_preset in_build_type)
    set(tasy_physics_physx_platform "")
    tasy_get_physx_platform(tasy_physics_physx_platform)

    if (in_build_type)
        if (${in_build_type} STREQUAL "Debug")
            set(${out_physx_preset} "vc17${tasy_physics_physx_platform}-cpu-only-debug" PARENT_SCOPE)
        else()
            set(${out_physx_preset} "vc17${tasy_physics_physx_platform}-cpu-only" PARENT_SCOPE)
        endif()
    else()
        get_property(generator_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
        if (${generator_is_multi_config})
            set(${out_physx_preset} "vc17${tasy_physics_physx_platform}-cpu-only$<$<CONFIG:Debug>:-debug>" PARENT_SCOPE)
        else()
            if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
                set(${out_physx_preset} "vc17${tasy_physics_physx_platform}-cpu-only-debug" PARENT_SCOPE)
            else()
                set(${out_physx_preset} "vc17${tasy_physics_physx_platform}-cpu-only" PARENT_SCOPE)
            endif()
        endif()
    endif()
endfunction(tasy_get_physx_preset)


function(tasy_fetch_physx)
    set(options)
    set(
        oneValueArgs
        SOURCE_DIR BINARY_DIR
        PACKMAN_PACKAGES_PATH
        OUT_PHYSX_COMPILE_DEFINITIONS OUT_PHYSX_OUTPUT_DIRECTORY OUT_PHYSX_INCLUDE_DIRECTORIES OUT_PHYSX_LIBRARIES
    )
    set(multiValueArgs)
    cmake_parse_arguments(
        ARG_FETCH_PHYSX
        "${options}" "${oneValueArgs}" "${multiValueArgs}"
        ${ARGN}
    )


    set(TASY_PHYSICS_PHYSX_PRESET "")
    set(TASY_PHYSICS_PHYSX_QUAD "")
    tasy_get_physx_preset(TASY_PHYSICS_PHYSX_PRESET "Debug") # FIXME: Debug only!
    tasy_get_physx_quad(TASY_PHYSICS_PHYSX_QUAD)
    message(STATUS "Determined PhysX preset: ${TASY_PHYSICS_PHYSX_PRESET}")
    message(STATUS "Determined PhysX quad: ${TASY_PHYSICS_PHYSX_QUAD}")

    if (NOT ARG_FETCH_PHYSX_OUT_PHYSX_COMPILE_DEFINITIONS)
        message(FATAL_ERROR "'OUT_PHYSX_COMPILE_DEFINITIONS' argument is required.")
    endif()
    if (NOT ARG_FETCH_PHYSX_OUT_PHYSX_OUTPUT_DIRECTORY)
        message(FATAL_ERROR "'OUT_PHYSX_OUTPUT_DIRECTORY' argument is required.")
    endif()
    if (NOT ARG_FETCH_PHYSX_OUT_PHYSX_LIBRARIES)
        message(FATAL_ERROR "'OUT_PHYSX_LIBRARIES' argument is required.")
    endif()
    if (NOT ARG_FETCH_PHYSX_OUT_PHYSX_INCLUDE_DIRECTORIES)
        message(FATAL_ERROR "'OUT_PHYSX_INCLUDE_DIRECTORIES' argument is required.")
    endif()

    if(NOT ARG_FETCH_PHYSX_SOURCE_DIR)
        set(ARG_FETCH_PHYSX_SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/physx-src")
    endif()
    if(NOT ARG_FETCH_PHYSX_BINARY_DIR)
        # set(physx_preset "")
        # tasy_get_physx_preset(physx_preset "Release")
        set(ARG_FETCH_PHYSX_BINARY_DIR "${ARG_FETCH_PHYSX_SOURCE_DIR}/physx/compiler/${TASY_PHYSICS_PHYSX_PRESET}")
        # unset(physx_preset)
    endif()
    if (NOT ARG_FETCH_PHYSX_PACKMAN_PACKAGES_PATH)
        set(ARG_FETCH_PHYSX_PACKMAN_PACKAGES_PATH "packages")
    endif()
    message(STATUS "Using PhysX source directory: ${ARG_FETCH_PHYSX_SOURCE_DIR}")
    message(STATUS "Using PhysX binary directory: ${ARG_FETCH_PHYSX_BINARY_DIR}")
    message(STATUS "Using PhysX PackMan packages path: ${ARG_FETCH_PHYSX_PACKMAN_PACKAGES_PATH}")

    FetchContent_Declare(
        PhysX
        GIT_REPOSITORY https://github.com/NVIDIA-Omniverse/PhysX.git
        GIT_TAG 107.3-physx-5.6.1
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SYSTEM
        SOURCE_DIR "${ARG_FETCH_PHYSX_SOURCE_DIR}"
        BINARY_DIR "${ARG_FETCH_PHYSX_BINARY_DIR}"
    )
    FetchContent_MakeAvailable(PhysX)
    set(physx_source_dir "")
    set(physx_binary_dir "")
    FetchContent_GetProperties(
        PhysX
        SOURCE_DIR physx_source_dir
        BINARY_DIR physx_binary_dir
    )
    # FetchContent_GetProperties() returns custom BINARY_DIR values verbatim (it only
    # canonicalizes its own default-named dirs), so a relative value here would make the
    # later file(GLOB ${physx_binary_dir}/*.sln) checks resolve against the wrong directory.
    if (NOT IS_ABSOLUTE "${physx_binary_dir}")
        get_filename_component(physx_binary_dir "${physx_binary_dir}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_BINARY_DIR}")
    endif()


    file(TO_NATIVE_PATH "${physx_source_dir}/${ARG_FETCH_PHYSX_PACKMAN_PACKAGES_PATH}" pm_packages_root)
    message(STATUS "Setting PM_PACKAGES_ROOT to '${pm_packages_root}' for this configure run.")
    # Scoped to this CMake process
    set(ENV{PM_PACKAGES_ROOT} "${pm_packages_root}")


    set(presets_source "${CMAKE_CURRENT_SOURCE_DIR}/cmake/physx_presets")
    set(presets_destination "${physx_source_dir}/physx/buildtools/presets")
    file(GLOB preset_files "${presets_source}/*.xml")
    foreach(preset_file IN LISTS preset_files)
        get_filename_component(preset_filename "${preset_file}" NAME)
        set(destination_file "${presets_destination}/${preset_filename}")
        message(STATUS "Copying preset '${preset_filename}' to '${destination_file}'.")
        file(COPY "${preset_file}" DESTINATION "${presets_destination}")
    endforeach()

    
    # XXX: PhysX can be built from source with FetchContent but needs to have freeglut dependencies built at configure-time
    # NOTE:
    # FetchContent_Declare(
    #     PhysX
    #     GIT_REPOSITORY https://github.com/NVIDIA-Omniverse/PhysX.git
    #     GIT_TAG 107.3-physx-5.6.1
    #     GIT_SHALLOW TRUE
    #     GIT_PROGRESS TRUE
    #     SYSTEM
    #     # SOURCE_DIR "physx-src"
    #     # BINARY_DIR "${ARG_FETCH_PHYSX_BINARY_DIR}"
    #     # SOURCE_SUBDIR "physx/source/compiler/cmake"
    #     SOURCE_SUBDIR "physx/compiler/public"
    # )
    # set(PHYSX_ROOT_DIR "${FETCHCONTENT_BASE_DIR}/physx-src/physx" CACHE PATH "Path to the root of the PhysX SDK" FORCE)
    # set(PX_OUTPUT_LIB_DIR ${CMAKE_LIBRARY_OUTPUT_DIRECTORY} CACHE PATH "Path to output PhysX libraries" FORCE)
    # set(PX_OUTPUT_BIN_DIR ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} CACHE PATH "Path to output PhysX binaries" FORCE)
    # set(TARGET_BUILD_PLATFORM "windows" CACHE STRING "The platform to build PhysX for (e.g., windows, linux, mac, switch)" FORCE)



    # file(GLOB destination_preset_files "${presets_destination}/*.xml")
    # foreach(destination_preset_file IN LISTS destination_preset_files)
    #     file(READ "${destination_preset_file}" preset_content)
    #     string(REGEX REPLACE "compiler=\"[^\"]+\"" "compiler=\"vc17\"" preset_content "${preset_content}")
    #     if (${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang")
    #         string(REGEX REPLACE "compiler=\"vc17\"" "compiler=\"clang++\"" preset_content "${preset_content}")
    #     endif()
    #     file(WRITE "${destination_preset_file}" "${preset_content}")
    # endforeach()

    # file(GLOB destination_preset_files "${presets_destination}/*.xml")
    # foreach(destination_preset_file IN LISTS destination_preset_files)
    #     file(READ "${destination_preset_file}" preset_content)
    #     if (${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang")
    #         string(REGEX REPLACE "([^\n]*)(</CMakeParams>)" "<cmakeParam name=\"CMAKE_CXX_COMPILER\" value=\"clang++\" comment=\"Force clang++ compiler\" />\n\\2" preset_content "${preset_content}")
    #     else()
    #         string(REGEX REPLACE "([^\n]*)(</CMakeParams>)" "<cmakeParam name=\"CMAKE_CXX_COMPILER\" value=\"cl.exe\" comment=\"Force cl.exe compiler\" />\n\\2" preset_content "${preset_content}")
    #     endif()
    #     file(WRITE "${destination_preset_file}" "${preset_content}")
    # endforeach()



    get_property(generator_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
        

    file(GLOB physx_solution_files ${physx_binary_dir}/*.sln)
    list(LENGTH physx_solution_files physx_solution_files_length)
    if (${physx_solution_files_length} EQUAL 0)
        message(STATUS "No PhysX solution files found in '${physx_binary_dir}'. Generating projects...")
        
        file(TO_NATIVE_PATH "physx/generate_projects.bat" generate_projects_path)
        message(STATUS "${generate_projects_path} ${TASY_PHYSICS_PHYSX_PRESET}")
        execute_process(
            COMMAND ${generate_projects_path} ${TASY_PHYSICS_PHYSX_PRESET}
            WORKING_DIRECTORY ${physx_source_dir}
            COMMAND_ERROR_IS_FATAL ANY
        )

        file(GLOB physx_solution_files_after ${physx_binary_dir}/*.sln)
        list(LENGTH physx_solution_files_after physx_solution_files_after_length)
        if (${physx_solution_files_after_length} EQUAL 0)
            message(FATAL_ERROR "Failed to generate PhysX projects. No solution files found in '${physx_binary_dir}' after generation.")
        endif()
    else()
        message(STATUS "PhysX solution files already exist in '${physx_binary_dir}'. Skipping project generation.")
    endif()


    set(physx_build_types debug release)
    set(physx_targets_to_build "PhysX" "PhysXCommon" "PhysXFoundation" "PhysXExtensions" "PhysXPvdSDK")
    foreach(build_type IN LISTS physx_build_types)
        set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/${build_type}")

        file(GLOB physx_output_directory_entries ${physx_output_directory}/PhysX_*)
        list(LENGTH physx_output_directory_entries physx_output_directory_entries_len)
        if (${physx_output_directory_entries_len} EQUAL 0)
            message(STATUS "No PhysX output files found in '${physx_output_directory}' for build type '${build_type}'. Building PhysX...")
            
            foreach(target IN LISTS physx_targets_to_build)
                message(STATUS "Building PhysX target '${target}' for build type '${build_type}'...")
                execute_process(
                    COMMAND ${CMAKE_COMMAND} --build . --config ${build_type} --target ${target}
                    WORKING_DIRECTORY ${physx_binary_dir}
                    COMMAND_ERROR_IS_FATAL ANY
                )
            endforeach()            

            file(GLOB physx_output_directory_entries_after ${physx_output_directory}/PhysX_*)
            list(LENGTH physx_output_directory_entries_after physx_output_directory_entries_after_len)
            if (${physx_output_directory_entries_after_len} EQUAL 0)
                message(FATAL_ERROR "Failed to build PhysX. No output files found in '${physx_output_directory}' for build type '${build_type}' after building.")
            endif()
        else()
            message(STATUS "PhysX output files already exist in '${physx_output_directory}' for build type '${build_type}'. Skipping PhysX build.")
        endif()
    endforeach()


    cmake_policy(SET CMP0091 NEW)
    if (${generator_is_multi_config})
        set(physx_compile_definitions "$<IF:$<CONFIG:Debug>,_DEBUG,NDEBUG>")
        set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/$<IF:$<CONFIG:Debug>,debug,release>")
        set(msvc_runtime_library "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

        message(STATUS "Using multi-config generator. Setting compile definitions and output directories with generator expressions.")
        message(STATUS "-- Compile definitions: ${physx_compile_definitions}")
        message(STATUS "-- PhysX output directory: ${physx_output_directory}")
        message(STATUS "-- MSVC runtime library: ${msvc_runtime_library}")
        
        set(${ARG_FETCH_PHYSX_OUT_PHYSX_COMPILE_DEFINITIONS} "${physx_compile_definitions}" PARENT_SCOPE)
        set(${ARG_FETCH_PHYSX_OUT_PHYSX_OUTPUT_DIRECTORY} "${physx_output_directory}" PARENT_SCOPE)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "${msvc_runtime_library}" CACHE STRING "MSVC runtime library" FORCE)
    else()
        if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
            set(physx_compile_definitions "_DEBUG")
            set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/debug")
            set(msvc_runtime_library "MultiThreadedDebugDLL")

            message(STATUS "Using single-config generator with Debug build type. Setting compile definitions and output directories for Debug.")
            message(STATUS "-- Compile definitions: ${physx_compile_definitions}")
            message(STATUS "-- PhysX output directory: ${physx_output_directory}")
            message(STATUS "-- MSVC runtime library: ${msvc_runtime_library}")

            set(${ARG_FETCH_PHYSX_OUT_PHYSX_COMPILE_DEFINITIONS} "_DEBUG" PARENT_SCOPE)
            set(${ARG_FETCH_PHYSX_OUT_PHYSX_OUTPUT_DIRECTORY} "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/debug" PARENT_SCOPE)
            set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDebugDLL" CACHE STRING "MSVC runtime library" FORCE)
        else()
            set(physx_compile_definitions "NDEBUG")
            set(physx_output_directory "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/release")
            set(msvc_runtime_library "MultiThreadedDLL")

            message(STATUS "Using single-config generator with non-Debug build type. Setting compile definitions and output directories for Release.")
            message(STATUS "-- Compile definitions: ${physx_compile_definitions}")
            message(STATUS "-- PhysX output directory: ${physx_output_directory}")
            message(STATUS "-- MSVC runtime library: ${msvc_runtime_library}")

            set(${ARG_FETCH_PHYSX_OUT_PHYSX_COMPILE_DEFINITIONS} "NDEBUG" PARENT_SCOPE)
            set(${ARG_FETCH_PHYSX_OUT_PHYSX_OUTPUT_DIRECTORY} "${physx_source_dir}/physx/bin/${TASY_PHYSICS_PHYSX_QUAD}/release" PARENT_SCOPE)
            set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL" CACHE STRING "MSVC runtime library" FORCE)
        endif()
    endif()


    set(${ARG_FETCH_PHYSX_OUT_PHYSX_INCLUDE_DIRECTORIES} "${physx_source_dir}/physx/include" PARENT_SCOPE)
    set(physx_library_suffix "")
    if (${CMAKE_SIZEOF_VOID_P} EQUAL 8)
        set(physx_library_suffix "_64")
    elseif (${CMAKE_SIZEOF_VOID_P} EQUAL 4)
        set(physx_library_suffix "_86")
    else()
        message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SIZEOF_VOID_P}-bit")
    endif()
    set(
        ${ARG_FETCH_PHYSX_OUT_PHYSX_LIBRARIES}
        "PhysXCommon${physx_library_suffix}"
        "PhysX${physx_library_suffix}"
        "PhysXFoundation${physx_library_suffix}"
        "PhysXExtensions_static${physx_library_suffix}"
        "PhysXPvdSDK_static${physx_library_suffix}"
        PARENT_SCOPE
    )
endfunction(tasy_fetch_physx)


function(tasy_copy_physx_dlls target physx_output_directory physx_libraries)
    set(physx_dlls "")
    foreach(physx_library IN LISTS physx_libraries)
        list(APPEND physx_dlls "${physx_output_directory}/${physx_library}.dll")
    endforeach()

    add_custom_command(
        TARGET ${target}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${physx_dlls}
            $<IF:$<CONFIG:Debug>,${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG},${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}>
        COMMENT "Copying PhysX DLLs from '${physx_output_directory}' to output directory of target '${target}'"
        USES_TERMINAL
    )
endfunction(tasy_copy_physx_dlls)

function(tasy_copy_physx_pdbs target physx_output_directory physx_libraries)
    set(physx_pbs "")
    foreach(physx_library IN LISTS physx_libraries)
        list(APPEND physx_pbs "${physx_output_directory}/${physx_library}.pdb")
    endforeach()

    # PhysX ships .pdb files for its Release build too, but this project doesn't need Release
    # debug symbols, so the copy is a no-op ("true", which ignores all arguments) outside Debug.
    add_custom_command(
        TARGET ${target}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E $<IF:$<CONFIG:Debug>,copy_if_different,true>
            ${physx_pbs}
            $<IF:$<CONFIG:Debug>,${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG},${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}>
        COMMENT "Copying PhysX debug symbols from '${physx_output_directory}' to output directory of target '${target}'"
        USES_TERMINAL
    )
endfunction(tasy_copy_physx_pdbs)

