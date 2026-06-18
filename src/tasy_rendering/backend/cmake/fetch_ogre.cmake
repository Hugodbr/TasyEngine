include(CMakeParseArguments)
include(FetchContent)

set(
    OGRE_PATCH_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/patch/0001-ogre-instantiation-const-uninit-cpp17.patch"
    CACHE
    FILEPATH
    "Optional patch file to apply to Ogre source before configure"
)

function(tasy_fetch_ogre)
    set(options PATCH_OFF)
    set(oneValueArgs PATCH_FILE)
    set(multiValueArgs)
    cmake_parse_arguments(
        ARG_FETCH_OGRE
        "${options}" "${oneValueArgs}" "${multiValueArgs}"
        ${ARGN}
    )
    
    if(NOT ARG_FETCH_OGRE_PATCH_OFF)
        set(_ogre_patch_args)
        set(_ogre_patch_file "${OGRE_PATCH_FILE}")
        message(STATUS "OGRE patching is enabled. Patch file: ${_ogre_patch_file}")
    
        if(ARG_FETCH_OGRE_PATCH_FILE)
            message(STATUS "Using custom OGRE patch file: ${_ogre_patch_file}")
            set(_ogre_patch_file "${ARG_FETCH_OGRE_PATCH_FILE}")
        else()
            message(STATUS "Using default OGRE patch file: ${_ogre_patch_file}")
        endif()


        get_filename_component(_ogre_patch_file_abs "${_ogre_patch_file}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
        if(NOT EXISTS "${_ogre_patch_file_abs}")
            message(FATAL_ERROR "OGRE patch file not found: ${_ogre_patch_file_abs}")
        endif()

        find_package(Git REQUIRED)
        set(_ogre_font_leak_patch "${CMAKE_CURRENT_SOURCE_DIR}/cmake/patch/0002-ogre-font-ttf-buffer-leak.patch")
        list(APPEND _ogre_patch_args
            PATCH_COMMAND
                ${CMAKE_COMMAND} -E chdir <SOURCE_DIR>
                ${GIT_EXECUTABLE} apply --whitespace=fix "${_ogre_patch_file_abs}"
            COMMAND
                ${CMAKE_COMMAND} -E chdir <SOURCE_DIR>
                ${GIT_EXECUTABLE} apply --whitespace=fix "${_ogre_font_leak_patch}"
        )
    else()
        message(STATUS "OGRE patching is disabled.")
    endif()

    # source: https://github.com/Proyecto3-FDI-UCM/2526-Grupo01-HUGO/blob/develop/CMakeLists.txt
    set(OGRE_BITES_NATIVE_DIALOG OFF CACHE BOOL "" FORCE)
    set(OGRE_BITES_STATIC_PLUGINS OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_BITES OFF CACHE BOOL "" FORCE) # SAMPLES!
    set(OGRE_BUILD_COMPONENT_BULLET OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_MESHLODGENERATOR OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_OVERLAY_IMGUI OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_PAGING OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_PROPERTY OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_TERRAIN OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_VOLUME OFF CACHE BOOL "" FORCE) # SAMPLES!
    set(OGRE_BUILD_DEPENDENCIES OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGINS ON CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_ASSIMP OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_BSP OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_DOT_SCENE OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_GLSLANG OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_RSIMAGE OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_STBI ON CACHE BOOL "" FORCE) # SAMPLES! CODEC!
    set(OGRE_BUILD_RENDERSYSTEM_D3D11 OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_GLES2 OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_D3D9 OFF CACHE BOOL "" FORCE)
    # Only GL3Plus is ever selected at runtime (tasy_rendering_backend_ogre.cpp looks up
    # "OpenGL 3+ Rendering Subsystem" specifically, with no fallback), so the legacy GL
    # render system is dead weight.
    set(OGRE_BUILD_RENDERSYSTEM_GL OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_TINY OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_RENDERSYSTEM_VULKAN OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(OGRE_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    set(OGRE_CONFIG_ENABLE_QUAD_BUFFER_STEREO OFF CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_DEPENDENCIES OFF CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_DOCS OFF CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_SAMPLES OFF CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_TOOLS OFF CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_VSPROPS OFF CACHE BOOL "" FORCE)
    set(OGRE_NODELESS_POSITIONING OFF CACHE BOOL "" FORCE)
    set(OGRE_STATIC OFF CACHE BOOL "" FORCE)

    set(OGRE_BUILD_COMPONENT_OVERLAY ON CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_RTSHADERSYSTEM ON CACHE BOOL "" FORCE)
    set(OGRE_BUILD_COMPONENT_SCENE_MANAGER ON CACHE BOOL "" FORCE)
    set(OGRE_BUILD_PLUGIN_OCTREE OFF CACHE BOOL "" FORCE) # TESTING!
    set(OGRE_BUILD_PLUGIN_PCZ OFF CACHE BOOL "" FORCE) # TESTING!
    set(OGRE_BUILD_PLUGIN_PFX ON CACHE BOOL "" FORCE) # TESTING!
    set(OGRE_BUILD_RENDERSYSTEM_GL3PLUS ON CACHE BOOL "" FORCE)
    set(OGRE_BUILD_RTSHADERSYSTEM_SHADERS ON CACHE BOOL "" FORCE)
    set(OGRE_CONFIG_FILESYSTEM_UNICODE ON CACHE BOOL "" FORCE)
    set(OGRE_COPY_DEPENDENCIES ON CACHE BOOL "" FORCE)
    set(OGRE_ENABLE_PRECOMPILED_HEADERS ON CACHE BOOL "" FORCE)
    set(OGRE_INSTALL_PDB OFF CACHE BOOL "" FORCE)
    set(OGRE_PROJECT_FOLDERS ON CACHE BOOL "" FORCE)

    # set(OGRE_CONFIG_STATIC_LINK_CRT TRUE CACHE BOOL "" FORCE)

    cmake_policy(SET CMP0148 NEW)
    FetchContent_Declare(
        ogre
        GIT_REPOSITORY https://github.com/OGRECave/ogre.git
        GIT_TAG "v14.5.2"
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SYSTEM
        ${_ogre_patch_args}
    )

    FetchContent_MakeAvailable(ogre)

    get_target_property(OGRE_INCLUDE_DIRECTORIES OgreMain INTERFACE_INCLUDE_DIRECTORIES)
    set_target_properties(OgreMain PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${OGRE_INCLUDE_DIRECTORIES}")
endfunction()
