cmake_minimum_required(VERSION 3.30)

project(shader_generator)
    # add_library(${PROJECT_NAME} INTERFACE)
    target_sources(
        lanretxe
        PUBLIC
            src/OgreSGTechniqueResolverListener.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/OgreSGTechniqueResolverListener.hpp
    )
