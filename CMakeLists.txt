cmake_minimum_required(VERSION 3.30)

project(tasy_engine)

include(FetchContent)
FetchContent_Declare(tasy_audio SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_audio)
FetchContent_Declare(tasy_compile_options SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_compile_options)
FetchContent_Declare(tasy_ecs SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_ecs)
FetchContent_Declare(tasy_input SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_input)
FetchContent_Declare(tasy_rendering SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_rendering)
FetchContent_Declare(tasy_utility SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_utility)
FetchContent_Declare(tasy_physics SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_physics)
FetchContent_Declare(tasy_component SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_component)
FetchContent_Declare(tasy_scripting SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_scripting)

FetchContent_MakeAvailable(
    tasy_compile_options # Tier 1 dependency: all other modules depend on this
    tasy_utility tasy_component # Tier 2 dependencies: depend on compile options, but not on each other 
    tasy_ecs tasy_input tasy_rendering tasy_physics tasy_scripting # Tier 3 dependencies: depend on tier 1 and 2, but not on each other
    tasy_audio
)

# message(STATUS "[DEBUG] CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")
add_executable(${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES ENABLE_EXPORTS TRUE)
target_compile_definitions(${PROJECT_NAME} PRIVATE TASY_API_EXPORT=true)


# We link them in the order of their tiers to ensure that dependencies are correctly resolved.
target_link_libraries(${PROJECT_NAME} PUBLIC tasy_compile_options) # link transitively
target_link_libraries(
    ${PROJECT_NAME}
    PUBLIC
    tasy_utility tasy_component
    tasy_ecs tasy_input tasy_rendering tasy_physics tasy_scripting
    tasy_audio
)

target_sources(${PROJECT_NAME} 
    PRIVATE
        src/tasy_engine/main.cpp
        src/tasy_engine/tasy_engine.cpp
        src/tasy_engine/tasy_game_api.cpp
        # src/tasy_engine/engine_utils/tasy_ogre_entity_bridge.cpp
    PUBLIC
        FILE_SET ${PROJECT_NAME}_headers
        TYPE HEADERS
        BASE_DIRS src/tasy_engine
        FILES
            src/tasy_engine/tasy_engine.hpp
            src/tasy_engine/tasy_api.hpp
            src/tasy_engine/tasy_game_api.hpp
            # src/tasy_engine/engine_utils/tasy_ogre_entity_bridge.hpp
)

# TODO: see if this can be moved to module
fmod_copy_dlls(${PROJECT_NAME})

