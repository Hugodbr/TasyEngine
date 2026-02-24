cmake_minimum_required(VERSION 3.30)

project(ogre_shader_generator)
    if (OGRE_SHADER_GENERATOR_TARGET)
        target_sources(
            ${OGRE_SHADER_GENERATOR_TARGET}
            PUBLIC
                src/OgreSGTechniqueResolverListener.cpp

            PUBLIC
                FILE_SET ${PROJECT_NAME}_HEADERS
                TYPE HEADERS
                BASE_DIRS src
                FILES
                    src/OgreSGTechniqueResolverListener.hpp
        )
    else()
        message(
            FATAL_ERROR
            "Variable `OGRE_SHADER_GENERATOR_TARGET` is not set by parent project.
            This variable must be set before a call to `add_subdirectory()`"
        )
    endif()
