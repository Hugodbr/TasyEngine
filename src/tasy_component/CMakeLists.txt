cmake_minimum_required(VERSION 3.30)

project(tasy_component)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility)

    add_library(${PROJECT_NAME} INTERFACE)
    target_link_libraries(${PROJECT_NAME} INTERFACE tasy_compile_options)
    target_link_libraries(${PROJECT_NAME} INTERFACE tasy_utility)    

    target_sources(${PROJECT_NAME}
        PUBLIC FILE_SET ${PROJECT_NAME}_HEADERS 
            TYPE HEADERS 
            BASE_DIRS . 
            FILES
                tasy_position.hpp
                tasy_orientation.hpp
                tasy_rect.hpp
                tasy_scale.hpp
                tasy_velocity.hpp
                tasy_acceleration.hpp
                tasy_button.hpp
                tasy_aabb.hpp
    )
