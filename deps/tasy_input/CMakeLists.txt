cmake_minimum_required(VERSION 3.30)

project(tasy_input)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    
    include(FetchContent)
    # FetchContent_Declare(
    #     tasy_utility
    #     SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    # )
    # FetchContent_MakeAvailable(tasy_utility)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options)

    include(cmake/fetch_sdl.cmake)
    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)
    target_link_libraries(${PROJECT_NAME} PUBLIC SDL3::SDL3)
    
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_input.cpp
        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_input.hpp
    )