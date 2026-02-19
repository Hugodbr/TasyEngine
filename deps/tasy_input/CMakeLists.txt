cmake_minimum_required(VERSION 3.30)

project(tasy_input)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
        
    include(cmake/fetch_sdl.cmake)
    add_library(${PROJECT_NAME})
    # add_subdirectory(${TASY_UTILITY_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/tasy_utility")
    
    # target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)
    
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