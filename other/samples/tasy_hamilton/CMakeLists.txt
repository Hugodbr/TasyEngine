cmake_minimum_required(VERSION 3.30)

project(tasy_hamilton)
    # find_program(
    #     CLANG_TIDY_EXE
    #     NAMES "clang-tidy"
    #     DOC "Path to clang-tidy executable"
    # )
    # すごいな！
    # set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE};-checks=*;-warnings-as-errors=*")
    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)

    include(FetchContent)
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_utility)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options)

    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_utility tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp
    )
