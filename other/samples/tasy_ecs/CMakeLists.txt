cmake_minimum_required(VERSION 3.30)

project(tasy_ecs)

    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_ECS_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_ecs)
    set(TASY_COMPILE_OPTIONS_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)

    add_subdirectory(TASY_ECS_DIRECTORY "${CMAKE_BINARY_DIR}/${PROJECT_NAME}_deps/tasy_ecs")
    add_subdirectory(TASY_COMPILE_OPTIONS_DIRECTORY "${CMAKE_BINARY_DIR}/${PROJECT_NAME}_deps/tasy_compile_options")

    add_executable(${PROJECT_NAME})
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_ecs tasy_compile_options)