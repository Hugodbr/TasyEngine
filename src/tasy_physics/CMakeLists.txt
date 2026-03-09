cmake_minimum_required(VERSION 3.30)

project(tasy_physics)
    add_library(${PROJECT_NAME} INTERFACE)

    # target_sources(${PROJECT_NAME}
    # PRIVATE
    #     src/tasy_physics.cpp
    # PUBLIC FILE_SET ${PROJECT_NAME}_headers TYPE HEADERS BASE_DIRS src 
    #     FILES
    #     src/tasy_physics.hpp
    # )
