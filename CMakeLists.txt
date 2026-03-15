cmake_minimum_required(VERSION 3.30)

project(ecstasy)

    include(FetchContent)
    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_engine
    )
    FetchContent_Declare(
        game_example
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/game_example
    )

    FetchContent_Declare(
        physx_main_loop
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/physx_main_loop
    )
    FetchContent_MakeAvailable(tasy_engine game_example physx_main_loop)

    add_custom_target(
        ${PROJECT_NAME} ALL
        DEPENDS tasy_engine game_example physx_main_loop
    )
