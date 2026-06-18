cmake_minimum_required(VERSION 3.30)

project(tasy_rendering_ogre)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    set(TASY_COMPONENT_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_component)
    include(FetchContent)
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_component
        SOURCE_DIR ${TASY_COMPONENT_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        ogre_shader_generator
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/ogre
    ) # We make this one available after we create our target
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility tasy_component)

    # CMAKE_RUNTIME_OUTPUT_DIRECTORY/CMAKE_LIBRARY_OUTPUT_DIRECTORY (no config suffix) are pinned to
    # the Debug paths by the "x64" CMakePresets entry, so for multi-config generators (Visual Studio)
    # they don't track which configuration is actually being installed. Embedding $<CONFIG> here picks
    # the right per-config directory at install time (install(DESTINATION) has supported generator
    # expressions since CMake 3.20) so Release Ogre binaries stop landing in bin/x64/Debug.
    set(
        OGRE_BIN_DIRECTORY
        "$<IF:$<CONFIG:Debug>,${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG},${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}>"
        CACHE STRING "Directory where Ogre DLLs will be copied to" FORCE
    )
    set(
        OGRE_LIB_DIRECTORY
        "$<IF:$<CONFIG:Debug>,${CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG},${CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE}>"
        CACHE STRING "Directory where Ogre libraries will be copied to" FORCE
    )
    set(OGRE_MEDIA_PATH "media" CACHE PATH "Directory where Ogre media will be copied to" FORCE)
    set(OGRE_CFG_INSTALL_PATH "${OGRE_BIN_DIRECTORY}" CACHE STRING "Directory where Ogre cfg files will be copied to" FORCE)

    include(cmake/fetch_ogre.cmake)
    tasy_fetch_ogre()

    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreMain tasy_compile_options)
    target_link_libraries(
        ${PROJECT_NAME}
        PUBLIC
            OgreRTShaderSystem
            RenderSystem_GL RenderSystem_GL3Plus
            Codec_STBI
            OgreOverlay
            tasy_component
    )
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)
    add_dependencies(
        ${PROJECT_NAME}
        Plugin_ParticleFX
    )
    set_target_properties(
        OgreMain OgreRTShaderSystem OgreGLSupport RenderSystem_GL RenderSystem_GL3Plus Codec_STBI OgreOverlay Plugin_ParticleFX
        PROPERTIES
            FOLDER OgreTargets
    )


    set(OGRE_SHADER_GENERATOR_TARGET ${PROJECT_NAME})
    FetchContent_MakeAvailable(ogre_shader_generator)
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            tasy_rendering_backend_ogre.cpp
            tasy_scene_elem_storage.cpp
            tasy_rendering_physics_debug.cpp

            2d_rendering/tasy_ui.cpp

            utils/tasy_gizmos.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_rendering_backend_ogre.hpp
                tasy_rendering_types.hpp
                tasy_scene_elem_storage.hpp
                tasy_rendering_physics_debug.hpp

                components/tasy_node.hpp
                components/tasy_camera.hpp
                components/tasy_light.hpp
                components/tasy_rendering_entity.hpp
                components/tasy_particle_generator.hpp
                components/tasy_world_image.hpp

                2d_rendering/tasy_ui.hpp
                2d_rendering/components/tasy_image2d.hpp
                2d_rendering/components/tasy_uitext.hpp
                2d_rendering/components/tasy_panel.hpp

                utils/tasy_rendering_ogre_path_loading.hpp
                utils/tasy_gizmos.hpp
    )

    
    set(ogre_binary_dir "")
    FetchContent_GetProperties(
        ogre
        BINARY_DIR ogre_binary_dir
    )
    if (NOT ogre_binary_dir)
        message(FATAL_ERROR "Ogre binary directory not set")
    # else()
    #     message(STATUS "Ogre binary directory: ${ogre_binary_dir}")
    endif()
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${ogre_binary_dir} --config $<CONFIG>
        # Ogre's install() rules have no per-component split, so the install above also drops
        # headers and an OGREConfig.cmake package (meant for external find_package(OGRE) consumers)
        # into bin/. Nothing in this build uses them (Ogre headers come from its build-tree include
        # dirs, and nothing here calls find_package(OGRE)), so delete them to keep bin/ clean.
        COMMAND ${CMAKE_COMMAND} -E rm -rf "${CMAKE_INSTALL_PREFIX}/CMake" "${CMAKE_INSTALL_PREFIX}/include"
        # Ogre's ogre_install_plugin() installs RUNTIME and ARCHIVE artifacts to the same
        # destination, so these plugins' .lib import libraries get duplicated into bin/ alongside
        # their .dll. The linker already has its own correct copy in lib/ (CMAKE_ARCHIVE_OUTPUT_DIRECTORY),
        # and nothing needs the .lib at runtime, so delete the redundant bin/ copies.
        COMMAND ${CMAKE_COMMAND} -E rm -f
            "${OGRE_BIN_DIRECTORY}/Codec_STBI$<$<CONFIG:Debug>:_d>.lib"
            "${OGRE_BIN_DIRECTORY}/Plugin_ParticleFX$<$<CONFIG:Debug>:_d>.lib"
            "${OGRE_BIN_DIRECTORY}/RenderSystem_GL$<$<CONFIG:Debug>:_d>.lib"
            "${OGRE_BIN_DIRECTORY}/RenderSystem_GL3Plus$<$<CONFIG:Debug>:_d>.lib"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/resources.cfg"
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}/resources.cfg"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/resources.cfg"
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}/resources.cfg"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ogre_binary_dir}/inst/bin/plugins.cfg"
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}/plugins.cfg"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ogre_binary_dir}/inst/bin/plugins.cfg"
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}/plugins.cfg"
        COMMENT "Installing Ogre targets (DLLs, media, etc.)"
        USES_TERMINAL
    )
