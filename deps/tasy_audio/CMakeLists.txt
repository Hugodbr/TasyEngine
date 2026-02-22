cmake_minimum_required(VERSION 3.30)

project(tasy_audio)

add_library(tasy_audio)

target_sources(
    tasy_audio
    PRIVATE
        src/tasy_audio.cpp
    PUBLIC
        FILE_SET tasy_audio_headers
        TYPE HEADERS
        BASE_DIRS src
        FILES
            src/tasy_audio.hpp
)

include(cmake/fetch_fmod.cmake)

target_link_libraries(tasy_audio PUBLIC fmod fmodstudio)
