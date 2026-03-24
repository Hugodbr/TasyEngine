cmake_minimum_required(VERSION 3.30)

project(
    tasy_scripting
    DESCRIPTION "Tasy scripting module"
    LANGUAGES C CXX
    VERSION 0.1.0
)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_UTILITY_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_utility)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)

    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR ${TASY_UTILITY_SOURCE_DIRECTORY}
    )
    FetchContent_Declare(
        sol3
        GIT_REPOSITORY https://github.com/ThePhD/sol2.git
        GIT_TAG v3.5.0
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SYSTEM
    )
    
    set(BUILD_LUA_AS_DLL OFF CACHE BOOL "Don't build Lua as a DLL since we want to link it statically" FORCE)
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility sol3)
    set(sol3_source_dir "")
    FetchContent_GetProperties(
        sol3
        SOURCE_DIR sol3_source_dir
    )

    # TODO: move to cmake/fetch_sol3.cmake
    set(tasy_scripting_current_project_source_dir ${PROJECT_SOURCE_DIR})
    set(tasy_scripting_current_project_name ${PROJECT_NAME})

    set(LUA_LIBRARIES "")
    set(LUA_INTERPRETER "")
    set(LUA_INCLUDE_DIRS "")
    set(LUA_VERSION_STRING "")
    set(LUABUILD_FOUND FALSE)

    set(PROJECT_SOURCE_DIR ${sol3_source_dir})
    set(PROJECT_NAME sol2)
    include(${sol3_source_dir}/cmake/Includes/Project.cmake)
    cmake_policy(SET CMP0169 OLD)
    find_package(LuaBuild REQUIRED)
    cmake_policy(SET CMP0169 NEW)
    set(PROJECT_SOURCE_DIR ${tasy_scripting_current_project_source_dir})
    set(PROJECT_NAME ${tasy_scripting_current_project_name})


    message(CHECK_START "Checking LuaBuild")
    list(APPEND CMAKE_MESSAGE_INDENT "  ")
    unset(missingComponents)

    message(CHECK_START "Finding LuaBuild")
    if (NOT ${LUABUILD_FOUND})
        list(APPEND missingComponents "LuaBuild")
        message(CHECK_FAIL "LuaBuild not found")
    else()
        message(CHECK_PASS "LuaBuild found")
    endif()
    list(POP_BACK CMAKE_MESSAGE_INDENT)

    if (missingComponents)
        message(CHECK_FAIL "Missing components: ${missingComponents}")
        message(FATAL_ERROR "LuaBuild is required but was not found. Please install LuaBuild and try again.")
    else()
        message(CHECK_PASS "All required components found")
        message(STATUS "Lua found, version: ${LUA_VERSION_STRING}")
        message(STATUS "Lua include dirs: ${LUA_INCLUDE_DIRS}")
        message(STATUS "Lua libraries: ${LUA_LIBRARIES}")
        message(STATUS "Lua interpreter: ${LUA_INTERPRETER}")
    endif()
    
    add_library(${PROJECT_NAME})
    target_link_libraries(
        ${PROJECT_NAME}
        PRIVATE
        tasy_compile_options
    )
    target_link_libraries(
        ${PROJECT_NAME}
        PUBLIC
        tasy_utility
        tasy_ecs
        sol2::sol2
        ${LUA_LIBRARIES}
    )

    target_include_directories(
        ${PROJECT_NAME}
        PUBLIC
        ${LUA_INCLUDE_DIRS}
    )
    set_target_properties(
        "liblua-${LUA_VERSION_STRING}"
        PROPERTIES
            FOLDER LuaTargets
    )


    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            tasy_lua_binder.cpp
            tasy_lua_component_registry.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_lua_binder.hpp
                tasy_lua_component_registry.hpp
    )
