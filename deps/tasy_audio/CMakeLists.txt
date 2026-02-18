cmake_minimum_required(VERSION 3.30)

project(tasy_audio)

add_library(tasy_audio
    src/tasy_audio.cpp
)

target_include_directories(tasy_audio PUBLIC
    src
    ${CMAKE_CURRENT_SOURCE_DIR}/fmod/api/core/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/fmod/api/studio/inc
)

include(cmake/fetch_fmod.cmake)

target_link_libraries(tasy_audio PRIVATE fmod fmodstudio)