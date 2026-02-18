cmake_minimum_required(VERSION 3.30)

project(tasy_music)

add_executable(tasy_music src/main.cpp)

add_subdirectory(../../../deps/tasy_audio tasy_audio_build)

target_link_libraries(tasy_music PRIVATE tasy_audio)

fmod_copy_dlls(tasy_music)
