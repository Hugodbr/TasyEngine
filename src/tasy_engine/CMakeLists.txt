cmake_minimum_required(VERSION 3.30)

project(tasy_engine)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)

    include(FetchContent)
    FetchContent_Declare(tasy_audio SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_audio)
    FetchContent_Declare(tasy_compile_options SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    FetchContent_Declare(tasy_ecs SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_ecs)
    FetchContent_Declare(tasy_input SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_input)
    FetchContent_Declare(tasy_rendering SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_rendering)
    FetchContent_Declare(tasy_utility SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    FetchContent_Declare(tasy_physics SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_physics)
    FetchContent_Declare(tasy_component SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_component)
    FetchContent_Declare(tasy_scripting SOURCE_DIR ${TASY_SOURCE_DIRECTORY}/src/tasy_scripting)

    FetchContent_MakeAvailable(
        tasy_compile_options # Tier 1 dependency: all other modules depend on this
        tasy_utility tasy_component # Tier 2 dependencies: depend on compile options, but not on each other 
        tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting # Tier 3 dependencies: depend on tier 1 and 2, but not on each other
        tasy_audio
    )

    # message(STATUS "[DEBUG] CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")
    add_executable(${PROJECT_NAME})
    set_target_properties(
        ${PROJECT_NAME}
        PROPERTIES
            ENABLE_EXPORTS TRUE
            # WIN32_EXECUTABLE TRUE
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE TASY_API_EXPORT=true)

    # XXX: Mockup of what to do to hide the console window in release mode.
    # if (CMAKE_BUILD_TYPE STREQUAL "Release" OR $<CONFIG:Release>)
    #     if (MSVC)
    #         target_link_options(${PROJECT_NAME} PRIVATE "/SUBSYSTEM:WINDOWS" "/ENTRY:mainCRTStartup")
    #     else()
    #         target_link_options(${PROJECT_NAME} PRIVATE "-mwindows" "-Wl,/ENTRY:mainCRTStartup")
    #     endif()
    # endif()

    set_target_properties(
        tasy_utility tasy_component tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting tasy_audio
        PROPERTIES
            FOLDER "TasyEngineTargets"
    )
    # We link them in the order of their tiers to ensure that dependencies are correctly resolved.
    target_link_libraries(${PROJECT_NAME} PUBLIC tasy_compile_options) # link transitively
    target_link_libraries(
        ${PROJECT_NAME}
        PUBLIC
        tasy_utility tasy_component
        tasy_ecs tasy_physics tasy_input tasy_rendering tasy_scripting
        tasy_audio
    )

    target_sources(${PROJECT_NAME} 
        PRIVATE
            main.cpp
            tasy_engine.cpp
            tasy_binding.cpp
            tasy_game_api.cpp
            tasy_lua_user.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_engine.hpp
                tasy_api.hpp
                tasy_bundle.hpp
                tasy_binding.hpp
                tasy_game_api.hpp
                tasy_lua_user.hpp
    )

    if(MSVC)
        target_compile_options(tasy_engine PUBLIC /bigobj)
    endif()

    
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tasy_engine_base_assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}
        CONFIGURATIONS Debug
        COMPONENT engine_assets
    )
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tasy_engine_base_assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}
        CONFIGURATIONS Release
        COMPONENT engine_assets
    )

    add_custom_command(
        TARGET tasy_engine
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component engine_assets
        COMMENT "Installing engine base assets folder"
        USES_TERMINAL
    )