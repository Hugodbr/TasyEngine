cmake_minimum_required(VERSION 3.30)

project(tasy_ecs_sample)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_ECS_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_ecs)
    set(TASY_COMPILE_OPTIONS_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)

    include(FetchContent)
    FetchContent_Declare(
        tasy_ecs
        SOURCE_DIR ${TASY_ECS_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_ecs)
    
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options tasy_ecs)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp
    )