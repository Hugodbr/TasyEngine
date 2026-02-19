# cmake_minimum_required(VERSION 3.30)

# project(lanretxe)

#     add_executable(${PROJECT_NAME})

#     target_sources(
#         ${PROJECT_NAME}
#         PRIVATE
#             src/main.cpp

#         PUBLIC
#             FILE_SET ${PROJECT_NAME}_HEADERS
#             TYPE HEADERS
#             BASE_DIRS src
#             FILES
#                 src/main.hpp
#     )

cmake_minimum_required(VERSION 3.30)

project(sdl_main_loop)    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_INPUT_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_input)
    
    add_subdirectory(${TASY_INPUT_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/tasy_input")
    add_executable(${PROJECT_NAME})
    # TODO: see nice way to propagate compile options except to Ogre
    # target_compile_options(
    #     ${PROJECT_NAME}
    #     PRIVATE
    #     -Wall
    #     -Werror
    #     -Wextra
    #     -Wpedantic
    # )
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_input)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )