cmake_minimum_required(VERSION 3.30)

project(physx_game_plugin)
    include(FetchContent)

    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../..
    )
    FetchContent_MakeAvailable(tasy_engine)

    add_library(physx_game_plugin MODULE)
    set_target_properties(
        physx_game_plugin
        PROPERTIES
            OUTPUT_NAME "game_plugin"
    )
    target_compile_definitions(physx_game_plugin PRIVATE TASY_API_IMPORT=true)
    target_link_libraries(physx_game_plugin PRIVATE tasy_engine)

    target_sources(
        physx_game_plugin 
        PRIVATE
            physx_game.cpp
            ray_cast_test.hpp
            sample_angry_balls.hpp
            sample_skyvengers.hpp
    )


    install(
        TARGETS physx_game_plugin
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}
        CONFIGURATIONS Debug
        COMPONENT physx_game_plugin_shared_lib
    )
    install(
        TARGETS physx_game_plugin
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}
        CONFIGURATIONS Release
        COMPONENT physx_game_plugin_shared_lib
    )
    install(
        FILES $<TARGET_PDB_FILE:physx_game_plugin>
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}
        CONFIGURATIONS Debug
        OPTIONAL
        COMPONENT physx_game_plugin_pdb
    )
    install(
        FILES $<TARGET_PDB_FILE:physx_game_plugin>
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}
        CONFIGURATIONS Release
        OPTIONAL
        COMPONENT physx_game_plugin_pdb
    )

    add_custom_command(
        TARGET physx_game_plugin
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component physx_game_plugin_shared_lib
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component physx_game_plugin_pdb
        COMMENT "Installing physx_game_plugin dynamic library and PDB files"
        USES_TERMINAL
    )


    # ASSETS---------------------------------------------------------------------

    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../game_example/assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG}
        CONFIGURATIONS Debug
        COMPONENT physx_game_assets
    )
    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../game_example/assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}
        CONFIGURATIONS Release
        COMPONENT physx_game_assets
    )

    add_custom_command(
        TARGET physx_game_plugin
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component physx_game_assets
        COMMENT "Installing physx_game_plugin assets folder"
        USES_TERMINAL
    )

    #----------------------------------------------------------------------------