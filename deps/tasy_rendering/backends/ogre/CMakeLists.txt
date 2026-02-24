cmake_minimum_required(VERSION 3.30)

project(tasy_rendering_ogre)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    include(FetchContent)
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        ogre_shader_generator
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/deps/ogre_shader_generator
    ) # We make this one available after we create our target
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility)

    set(OGRE_BIN_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre DLLs will be copied to")
    set(OGRE_LIB_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre libraries will be copied to")
    set(CMAKE_INSTALL_PREFIX "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/.." CACHE PATH "Directory where the final executable and its dependencies will be installed to" FORCE)
    set(OGRE_MEDIA_PATH "media" CACHE PATH "Directory where Ogre media will be copied to" FORCE)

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
    )
    add_dependencies(${PROJECT_NAME} OgreBites OgreVolume DefaultSamples SampleBrowser)
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)

    set(OGRE_SHADER_GENERATOR_TARGET ${PROJECT_NAME})
    FetchContent_MakeAvailable(ogre_shader_generator)
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_rendering_backend_ogre.cpp
            src/tasy_node_storage.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_rendering_backend_ogre.hpp
                src/tasy_node_storage.hpp
                src/tasy_rendering_types.hpp
    )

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
