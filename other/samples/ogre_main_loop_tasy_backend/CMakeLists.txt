# cmake_minimum_required(VERSION 3.30...3.10)

# project(lanretxe)
#     set(OGRE_BIN_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre DLLs will be copied to")
#     set(OGRE_LIB_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY} CACHE PATH "Directory where Ogre libraries will be copied to")
#     set(CMAKE_INSTALL_PREFIX "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/.." CACHE PATH "Directory where the final executable and its dependencies will be installed to" FORCE)
#     # set(OGRE_MEDIA_PATH "Media" CACHE PATH "Directory where Ogre media will be copied to")

#     include(cmake/fetch_ogre.cmake)
#     lanretxe_fetch_ogre()

#     add_executable(${PROJECT_NAME})
#     add_subdirectory(deps/ogre/shader_generator)
    
#     # TODO: @Eric11195 Remove linking and fetching ogre directly. And instead link with tasy_rendering after adding it as a subdirectory
#     target_link_libraries(${PROJECT_NAME} PRIVATE OgreMain)
#     target_link_libraries(${PROJECT_NAME} PRIVATE OgreRTShaderSystem)

#     target_sources(
#         ${PROJECT_NAME}
#         PRIVATE
#             src/main.cpp

#         PUBLIC
#             FILE_SET ${PROJECT_NAME}_headers
#             TYPE HEADERS
#             BASE_DIRS src
#             FILES
#                 src/main.hpp
#     )

#     install(
#         DIRECTORY ${OGRE_MEDIA_DIR}
#         DESTINATION "Media"
#         # PATTERN ".git" EXCLUDE
#     )
#     add_custom_target(
#         lanretxe_install_all ALL DEPENDS ${PROJECT_NAME}
#         COMMAND ${CMAKE_COMMAND} --install "${CMAKE_BINARY_DIR}" --config $<CONFIG>
#         USES_TERMINAL
#     )

cmake_minimum_required(VERSION 3.30)

project(ogre_main_loop_tasy_backend)    
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
    set(TASY_RENDERING_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_rendering)
    
    add_subdirectory(${TASY_RENDERING_SOURCE_DIRECTORY} "${CMAKE_BINARY_DIR}/tasy_rendering")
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
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_rendering)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/main.cpp

        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/main.hpp
    )
    