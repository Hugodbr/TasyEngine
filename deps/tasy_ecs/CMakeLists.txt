cmake_minimum_required(VERSION 3.30)

project(tasy_ecs)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    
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

    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)
    
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/world/tasy_storage.cpp
            src/tasy_registry.cpp
            src/tasy_world.cpp
            src/tasy_resource.cpp

        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/world/tasy_storage.hpp
                src/world/tasy_view_traits.hpp
                src/world/tasy_view_common.hpp
                src/world/tasy_view_leading.hpp
                src/world/tasy_view.hpp
                src/tasy_registry.hpp
                src/tasy_world.hpp
                src/tasy_registrable.hpp
                src/tasy_entity.hpp
                src/tasy_component.hpp
                src/tasy_resource.hpp
    )