cmake_minimum_required(VERSION 3.30)

project(tasy_utility)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/deps/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options)
    if(NOT TARGET tasy_utility)
        add_library(${PROJECT_NAME})
    endif()
        if (MSVC)
            enable_cxx_compiler_flag_if_supported(FLAG "/Zc:__cplusplus" TARGET ${PROJECT_NAME} REQUIRED)
        endif()
        target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            src/tasy_any_vector.cpp
            src/tasy_any_sparse_set.cpp
            src/tasy_sparse_set.cpp
            src/tasy_error.cpp
        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS src
            FILES
                src/tasy_any_vector.hpp
                src/tasy_any_sparse_set.hpp
                src/tasy_sparse_set.hpp
                src/tasy_identifier.hpp
                src/tasy_identifier_allocator.hpp
                src/tasy_error.hpp

                src/tasy_type_list.hpp
                src/tasy_tuple.hpp

                src/hamilton/tasy_vec.hpp
                src/hamilton/tasy_quaternion.hpp
                src/hamilton/tasy_spatial.hpp
    )
