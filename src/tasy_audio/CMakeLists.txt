cmake_minimum_required(VERSION 3.30)

project(tasy_audio)
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tasy_compile_options"
    )
    FetchContent_MakeAvailable(tasy_compile_options)

    add_library(tasy_audio)
    target_link_libraries(tasy_audio PRIVATE tasy_compile_options)

    target_sources(
        tasy_audio
        PRIVATE
            tasy_audio.cpp
        PUBLIC
            FILE_SET tasy_audio_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_audio.hpp
                tasy_speaker.hpp
    )

    include(cmake/fetch_fmod.cmake)

    target_link_libraries(tasy_audio PUBLIC fmod fmodstudio)
    fmod_copy_dlls(tasy_audio)
