cmake_minimum_required(VERSION 3.30)

project(ogre_main_loop_tasy_backend)    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_RENDERING_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_rendering)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_rendering
        SOURCE_DIR ${TASY_RENDERING_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        ogre_ssr
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/ogre-ssr
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_rendering)
    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options tasy_rendering)
    
    set(OGRE_SSR_TARGET ${PROJECT_NAME})
    FetchContent_MakeAvailable(ogre_ssr)
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )
    