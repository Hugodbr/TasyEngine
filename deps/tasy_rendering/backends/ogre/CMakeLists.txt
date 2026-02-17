cmake_minimum_required(VERSION 3.30)

project(tasy_rendering_ogre)
    set(OGRE_BIN_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre DLLs will be copied to")
    set(OGRE_LIB_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre libraries will be copied to")
    set(CMAKE_INSTALL_PREFIX "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/.." CACHE PATH "Directory where the final executable and its dependencies will be installed to" FORCE)

    include(cmake/fetch_ogre.cmake)
    tasy_fetch_ogre()

    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    
    add_library(${PROJECT_NAME})
    add_subdirectory(${TASY_UTILITY_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/tasy_utility")
    
    target_link_libraries(${PROJECT_NAME} PRIVATE OgreMain)
    target_link_libraries(
        ${PROJECT_NAME}
        PUBLIC
            OgreRTShaderSystem
            RenderSystem_GL RenderSystem_GL3Plus
            Codec_STBI
            Plugin_ParticleFX
            Plugin_OctreeSceneManager Plugin_PCZSceneManager Plugin_OctreeZone
            OgreBites
            OgreVolume
            DefaultSamples
    )
    add_dependencies(${PROJECT_NAME} SampleBrowser)
    # target_link_libraries(${PROJECT_NAME} INTERFACE DefaultSamples)
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)

    set(OGRE_SHADER_GENERATOR_TARGET ${PROJECT_NAME})
    add_subdirectory(deps/ogre_shader_generator)
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_rendering_backend_ogre.cpp
            src/tasy_node_storage.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_rendering_backend_ogre.hpp
                src/tasy_node_storage.hpp
                src/tasy_rendering_types.hpp
    )

    message(STATUS "[DEBUG] OGRE_MEDIA_DIR=${OGRE_MEDIA_DIR}")
    message(STATUS "[DEBUG] ogre_SOURCE_DIR=${ogre_SOURCE_DIR}")
    install(
        DIRECTORY ${OGRE_MEDIA_DIR}
        DESTINATION "Media"
        # PATTERN ".git" EXCLUDE
    )
    add_custom_target(
        tasy_rendering_ogre_install_all ALL DEPENDS ${PROJECT_NAME}
        COMMAND ${CMAKE_COMMAND} --install "${CMAKE_BINARY_DIR}" --config $<CONFIG>
        USES_TERMINAL
    )
