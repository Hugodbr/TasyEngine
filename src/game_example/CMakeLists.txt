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

    # install our .dll to the same directory as the engine executable, i.e. CMAKE_RUNTIME_OUTPUT_DIRECTORY
    install(
        TARGETS game_plugin 
        LIBRARY DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        ARCHIVE DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
    # pdb too
    install(
        FILES $<TARGET_PDB_FILE:game_plugin> 
        DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        OPTIONAL
    )

    add_custom_target(game_plugin_install ALL
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR}
    )