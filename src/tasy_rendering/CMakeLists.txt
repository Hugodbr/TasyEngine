cmake_minimum_required(VERSION 3.30)

project(tasy_rendering)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_rendering_ogre
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/backend
    )
    FetchContent_Declare(
        tasy_ecs 
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_ecs
    )
    FetchContent_Declare(
        tasy_component 
        SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_component
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_rendering_ogre tasy_component tasy_ecs)
    
    add_library(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_rendering_ogre tasy_component tasy_ecs)
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            frontend/tasy_rendering_frontend.cpp
            2d_rendering/tasy_ui.cpp
            #tasy_rendering_system.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS .
            FILES
                frontend/tasy_rendering_frontend.hpp
                #tasy_rendering_system.hpp
                2d_rendering/tasy_ui.hpp
                2d_rendering/components/tasy_image2d.hpp

    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            frontend/tasy_rendering_frontend.cpp
            2d_rendering/tasy_ui.cpp
            
            frontend/tasy_rendering_frontend.hpp
            2d_rendering/tasy_ui.hpp
            2d_rendering/components/tasy_image2d.hpp
    )