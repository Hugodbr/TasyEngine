# BUG: DEPRECATED
message(WARNING "[physx_main_loop] Building this project is deprecated.")

cmake_minimum_required(VERSION 3.30)

project(
    physx_main_loop
    VERSION 0.1.0
    DESCRIPTION "A sample demonstrating the main loop of a game using PhysX for physics simulation."
    LANGUAGES C CXX
)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    include(FetchContent)
    FetchContent_Declare(
        tasy_physics
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_physics
    )

    FetchContent_MakeAvailable(tasy_physics)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_physics)

    target_sources(
        ${PROJECT_NAME} 
        PRIVATE
            main.cpp
    )