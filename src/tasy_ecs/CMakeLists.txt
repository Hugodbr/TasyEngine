cmake_minimum_required(VERSION 3.30)

project(tasy_ecs)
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

    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_utility)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)
    
    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            tasy_ecs.cpp
            world/tasy_storage.cpp
            tasy_registry.cpp
            tasy_world.cpp
            tasy_resource.cpp        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_ecs.hpp
                world/tasy_storage.hpp
                world/tasy_view_traits.hpp
                world/tasy_view_common.hpp
                world/tasy_view_leading.hpp
                world/tasy_view.hpp
                tasy_registry.hpp
                tasy_world.hpp
                tasy_registrable.hpp
                tasy_entity.hpp
                tasy_component.hpp
                tasy_resource.hpp
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            tasy_ecs.cpp
            world/tasy_storage.cpp
            tasy_registry.cpp
            tasy_world.cpp
            tasy_resource.cpp
                    
            tasy_ecs.hpp
            world/tasy_storage.hpp
            world/tasy_view_traits.hpp
            world/tasy_view_common.hpp
            world/tasy_view_leading.hpp
            world/tasy_view.hpp
            tasy_registry.hpp
            tasy_world.hpp
            tasy_registrable.hpp
            tasy_entity.hpp
            tasy_component.hpp
            tasy_resource.hpp
    )