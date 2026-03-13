cmake_minimum_required(VERSION 3.30)


project(ogre_ssr)
    if (OGRE_SSR_TARGET)
        target_sources(
            ${OGRE_SSR_TARGET}
            PUBLIC
                ssr_logic.cpp
                ssr_compositor.cpp

            PUBLIC
                FILE_SET ${PROJECT_NAME}_HEADERS
                TYPE HEADERS
                BASE_DIRS .
                FILES
                    ssr_logic.hpp
                    ssr_compositor.hpp
                    ListenerFactoryLogic.hpp
        )

        # TODO: clean installation logic
        install(
            DIRECTORY media/
            DESTINATION Media/materials/scripts
            PATTERN "ssr/*" EXCLUDE
        )
        install(
            DIRECTORY media/ssr/
            DESTINATION Media/materials/programs/GLSL400
        )
    else()
        message(
            FATAL_ERROR
            "Variable `OGRE_SSR_TARGET` is not set by parent project.
            This variable must be set before a call to `add_subdirectory()`"
        )
    endif()
