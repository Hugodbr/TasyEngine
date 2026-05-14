cmake_minimum_required(VERSION 3.30)

project(ecstasy)
    option(ENABLE_ASAN "Enable AddressSanitizer" ON)

    if (ENABLE_ASAN AND MSVC)
        add_compile_options(
            /fsanitize=address
            /Zi
        )

        add_link_options(
            /DEBUG
        )
    endif()

    option(ECSTASY_BUILD_SAMPLES "Build samples" ON)
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)

    include(FetchContent)
    FetchContent_Declare(
        tasy_engine
        SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/tasy_engine
    )
    if (${ECSTASY_BUILD_SAMPLES})
        FetchContent_Declare(
            game_example
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/game_example
        )

        # TODO enable switch to decide if we want to build samples or not
        # FetchContent_Declare(
        #     physx_main_loop
        #     SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/physx_main_loop
        # )
        FetchContent_Declare(
            ogre_main_loop
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/ogre_main_loop
        )
        FetchContent_Declare(
            sdl_main_loop
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/sdl_main_loop
        )
        FetchContent_Declare(
            tasy_music
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/tasy_music
        )
        FetchContent_Declare(
            physx_game_plugin
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/physx_game_plugin
        )
    endif()
    

    FetchContent_MakeAvailable(tasy_engine)
    if (${ECSTASY_BUILD_SAMPLES})
        FetchContent_MakeAvailable(
            game_example
            ogre_main_loop sdl_main_loop tasy_music
            # physx_main_loop
            physx_game_plugin
        )
        set_target_properties(
            game_plugin
            ogre_main_loop
            sdl_main_loop
            tasy_music
            # physx_main_loop
            physx_game_plugin
            PROPERTIES
                FOLDER "TasySampleTargets"
        )
    endif()


    add_custom_target(
        ${PROJECT_NAME} ALL
        DEPENDS
            tasy_engine
    )
    if (${ECSTASY_BUILD_SAMPLES})
        add_dependencies(
            ${PROJECT_NAME}
            game_plugin
            ogre_main_loop sdl_main_loop tasy_music
            # physx_main_loop
            physx_game_plugin
        )
    endif()
