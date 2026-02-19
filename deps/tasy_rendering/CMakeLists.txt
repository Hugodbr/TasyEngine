cmake_minimum_required(VERSION 3.30)

project(tasy_rendering)
    add_library(${PROJECT_NAME})

    # XXX: if we had more rendering backends here we would choose which
    add_subdirectory(backends/ogre)

    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    add_subdirectory(${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/${PROJECT_NAME}_deps/tasy_compile_options")

    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_rendering_ogre)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_rendering_frontend.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_rendering_frontend.hpp
    )