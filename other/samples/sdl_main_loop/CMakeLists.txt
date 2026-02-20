cmake_minimum_required(VERSION 3.30)

project(sdl_main_loop)    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_INPUT_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_input)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_input
        SOURCE_DIR ${TASY_INPUT_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_input)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_input tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )