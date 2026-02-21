cmake_minimum_required(VERSION 3.30)

project(tasy_engine)

add_subdirectory(deps/tasy_audio)
add_subdirectory(deps/tasy_compile_options)
add_subdirectory(deps/tasy_ecs)
add_subdirectory(deps/tasy_input)
add_subdirectory(deps/tasy_rendering)
add_subdirectory(deps/tasy_utility)
add_subdirectory(deps/tasy_physics)
add_subdirectory(deps/tasy_component)
add_subdirectory(deps/tasy_scripting)

add_executable(${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} PRIVATE
    tasy_audio
    tasy_ecs
    tasy_input
    tasy_rendering
    tasy_utility
    tasy_physics
    tasy_component
    tasy_scripting
    tasy_compile_options
    )

target_sources(${PROJECT_NAME} 
PRIVATE
    src/main.cpp
    src/tasy_engine.cpp
PUBLIC FILE_SET ${PROJECT_NAME}_headers TYPE HEADERS BASE_DIRS src 
    FILES
    src/tasy_engine.hpp
)

