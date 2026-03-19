cmake_minimum_required(VERSION 3.30)

project(
    tasy_music
    VERSION 0.1.0
    DESCRIPTION "A sample demonstrating the main loop of a game using TASY for music playback."
    LANGUAGES C CXX
)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    include(FetchContent)
    FetchContent_Declare(
        tasy_audio
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_audio
    )

    FetchContent_MakeAvailable(tasy_audio)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_audio)

    target_sources(
        ${PROJECT_NAME} 
        PRIVATE
            src/main.cpp
    )