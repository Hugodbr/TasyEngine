cmake_minimum_required(VERSION 3.30)

project(tasy_music)

include(FetchContent)
FetchContent_Declare(
    tasy_compile_options
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../deps/tasy_compile_options
)
FetchContent_Declare(
    tasy_audio
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../deps/tasy_audio
)
FetchContent_MakeAvailable(
    # tasy_compile_options
    tasy_audio
)

add_executable(tasy_music src/main.cpp)
target_link_libraries(tasy_music PRIVATE tasy_audio)
fmod_copy_dlls(tasy_music)
