cmake_minimum_required(VERSION 3.30)

project(tasy_component)
    add_library(${PROJECT_NAME})

    target_sources(${PROJECT_NAME}
    PRIVATE
        src/tasy_component.cpp
    PUBLIC FILE_SET ${PROJECT_NAME}_headers TYPE HEADERS BASE_DIRS src 
        FILES
        src/tasy_component.hpp
    )
