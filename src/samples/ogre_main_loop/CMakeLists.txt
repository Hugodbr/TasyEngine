cmake_minimum_required(VERSION 3.30)

project(
    ogre_main_loop
    VERSION 0.1.0
    DESCRIPTION "A sample demonstrating the main loop of a game using Ogre for rendering."
    LANGUAGES C CXX
)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    include(FetchContent)
    FetchContent_Declare(
        tasy_rendering
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_rendering
    )

    FetchContent_MakeAvailable(tasy_rendering)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_rendering)

    target_sources(
        ${PROJECT_NAME} 
        PRIVATE
            src/main.cpp
    )


project(
    ogre_main_loop_ui
    VERSION 0.1.0
    DESCRIPTION "A sample demonstrating the main loop of a game using Ogre for rendering UI."
    LANGUAGES C CXX
)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    include(FetchContent)
    FetchContent_Declare(
        tasy_rendering
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_rendering
    )
    FetchContent_Declare(
        tasy_input
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_input
    )
    FetchContent_MakeAvailable(tasy_rendering tasy_input)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_rendering tasy_input)

    target_sources(
        ${PROJECT_NAME} 
        PRIVATE
            src/main_ogre_ui.cpp
    )