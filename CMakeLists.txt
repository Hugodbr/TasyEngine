cmake_minimum_required(VERSION 3.30)

project(ecstasy)
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)

    include(FetchContent)
    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_engine
    )
    FetchContent_MakeAvailable(tasy_engine)

    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT tasy_engine)
