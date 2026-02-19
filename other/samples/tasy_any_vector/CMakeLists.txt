cmake_minimum_required(VERSION 3.30)

project(any_vec)
    add_compile_options(
        -Wall
        -Werror
        -Wextra
        -Wpedantic
    )
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_ANY_VECTOR_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_utility)
    add_subdirectory(${TASY_ANY_VECTOR_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/${PROJECT_NAME}_deps/tasy_utility")
    add_subdirectory(${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options "${CMAKE_BINARY_DIR}/${PROJECT_NAME}_deps/tasy_compile_options")

    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_utility tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            main.cpp
    )