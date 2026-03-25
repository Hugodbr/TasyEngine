cmake_minimum_required(VERSION 3.30)

project(tasy_input)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_ecs
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_ecs
    )
    FetchContent_Declare(
        tasy_component
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_component
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility tasy_component)

    include(cmake/fetch_sdl.cmake)
    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options tasy_utility PUBLIC tasy_component tasy_ecs)
    target_link_libraries(${PROJECT_NAME} PUBLIC SDL3::SDL3)
    set_target_properties(
        SDL3-shared SDL3_test SDL_uclibc
        PROPERTIES
            FOLDER SDLTargets
    )

    
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            tasy_input.cpp
        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_input.hpp
                # component/tasy_button.hpp
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            tasy_input.cpp
            
            tasy_input.hpp
            # component/tasy_button.hpp
    )