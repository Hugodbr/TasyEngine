cmake_minimum_required(VERSION 3.30)

project(ecstasy)
    option(ECSTASY_BUILD_SAMPLES "Build samples" ON)
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)

    include(FetchContent)
    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_engine
    )
    if (${ECSTASY_BUILD_SAMPLES})
        FetchContent_Declare(
            physx_game_plugin
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/physx_game_plugin
        )
    endif()

    FetchContent_MakeAvailable(tasy_engine)
    if (${ECSTASY_BUILD_SAMPLES})
        FetchContent_MakeAvailable(physx_game_plugin)
        set_target_properties(
            physx_game_plugin
            PROPERTIES
                FOLDER "TasyDLLSampleTargets"
        )
    endif()

    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT tasy_engine)
