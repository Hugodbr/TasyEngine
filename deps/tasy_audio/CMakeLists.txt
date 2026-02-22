cmake_minimum_required(VERSION 3.30)

project(tasy_audio)

add_library(tasy_audio
    src/tasy_audio.cpp
)

include(cmake/fetch_fmod.cmake)

target_link_libraries(tasy_audio PUBLIC fmod fmodstudio)
