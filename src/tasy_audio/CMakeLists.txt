cmake_minimum_required(VERSION 3.30)

project(tasy_audio)
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tasy_compile_options"
    )
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tasy_utility"
    )
    FetchContent_Declare(
        tasy_ecs
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tasy_ecs"
    )
    FetchContent_Declare(
        tasy_component
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tasy_component"
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility tasy_ecs tasy_component)

    add_library(tasy_audio)
    target_link_libraries(tasy_audio PRIVATE tasy_compile_options PUBLIC tasy_utility tasy_ecs tasy_component)

    target_sources(
        tasy_audio
        PRIVATE
            tasy_audio.cpp
        PUBLIC
            FILE_SET tasy_audio_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                banks_flags.hpp
                tasy_audio.hpp
                tasy_bank.hpp
                tasy_listener.hpp
                tasy_speaker.hpp
                tasy_speaker_core.hpp
                tasy_speaker_spatial.hpp
                tasy_event.hpp
    )

    include(cmake/fetch_fmod.cmake)

    target_link_libraries(tasy_audio PUBLIC fmod fmodstudio)
    fmod_copy_dlls(tasy_audio)
