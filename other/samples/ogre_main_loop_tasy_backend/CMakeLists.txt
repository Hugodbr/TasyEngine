cmake_minimum_required(VERSION 3.30)

project(ogre_main_loop_tasy_backend)    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_RENDERING_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_rendering)
    
    include(cmake/compile_options.cmake)
    add_subdirectory(${TASY_RENDERING_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/tasy_rendering")
    add_executable(${PROJECT_NAME})

    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_rendering)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )
    