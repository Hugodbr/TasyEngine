cmake_minimum_required(VERSION 3.30)

project(tasy_scripting)
    add_library(${PROJECT_NAME})

    target_sources(${PROJECT_NAME}
    PRIVATE
        tasy_scripting.cpp
    PUBLIC FILE_SET ${PROJECT_NAME}_headers TYPE HEADERS BASE_DIRS .
        FILES
        tasy_scripting.hpp
    )
