cmake_minimum_required(VERSION 3.20)
project(lua_experiment)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include dependency fetching logic (Lua + Sol2)
include(cmake/fetch_sol.cmake)

add_executable(lua_test src/main.cpp)

# Le decimos al compilador que la carpeta 'src' es donde viven nuestros .hpp
target_include_directories(lua_test PRIVATE src)

# Link dependencies:
# - sol2::sol2 (Header-only C++ binding wrapper)
# - lua_lib (Static library built from official source)
target_link_libraries(lua_test 
    PRIVATE 
    sol2::sol2
    lua_lib
)

# Post-build: Copy the Lua script to the binary output directory
add_custom_command(TARGET lua_test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/script.lua"
    "$<TARGET_FILE_DIR:lua_test>/script.lua"
)