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
    FetchContent_MakeAvailable(tasy_engine game_example)

    add_custom_target(
        ${PROJECT_NAME} ALL
        DEPENDS tasy_engine game_example
    )
