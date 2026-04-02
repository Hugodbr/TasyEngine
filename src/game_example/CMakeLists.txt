cmake_minimum_required(VERSION 3.30)

project(game_example)
    include(FetchContent)

    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../..
    )
    FetchContent_MakeAvailable(tasy_engine)

    add_library(game_plugin MODULE)
    target_compile_definitions(game_plugin PRIVATE TASY_API_IMPORT=true)
    target_link_libraries(game_plugin PRIVATE tasy_engine)

    target_sources(
        game_plugin 
        PRIVATE
            game.cpp
    )


    install(
        TARGETS game_plugin
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMPONENT game_plugin_shared_lib
    )
    install(
        FILES $<TARGET_PDB_FILE:game_plugin> 
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        OPTIONAL
        COMPONENT game_plugin_pdb
    )

    add_custom_command(
        TARGET game_plugin
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_plugin_shared_lib
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_plugin_pdb
        COMMENT "Installing game_plugin dynamic library and PDB files"
        USES_TERMINAL
    )


    # ASSETS---------------------------------------------------------------------

    install(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMPONENT game_assets
    )

    add_custom_command(
        TARGET game_plugin
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --config $<CONFIG> --component game_assets
        COMMENT "Installing assets folder"
        USES_TERMINAL
    )
    
    #----------------------------------------------------------------------------
