cmake_minimum_required(VERSION 3.30)

project(tasy_utility)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)
    set(TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY ${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options)
    
    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR ${TASY_COMPILE_OPTIONS_SOURCE_DIRECTORY}
    )
    FetchContent_MakeAvailable(tasy_compile_options)

    add_library(${PROJECT_NAME})
    if (MSVC)
        enable_cxx_compiler_flag_if_supported(FLAG "/Zc:__cplusplus" TARGET ${PROJECT_NAME})
        # XXX: we already checked for constant-evaluation errors manually, so its safe to turn them off from here
        target_compile_definitions(${PROJECT_NAME} PUBLIC TASY_ERROR_SILENCE_CONSTEVAL_WARNING_MSVC=true)
    endif()
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options)

    target_sources(
        ${PROJECT_NAME}
        PRIVATE
            tasy_any_vector.cpp
            tasy_any_sparse_set.cpp
            tasy_sparse_set.cpp
            tasy_error.cpp
            tasy_registry.cpp
            tasy_chrono.cpp
        
        PUBLIC
            FILE_SET ${PROJECT_NAME}_HEADERS
            TYPE HEADERS
            BASE_DIRS .
            FILES
                tasy_export.hpp
                tasy_any_vector.hpp
                tasy_any_sparse_set.hpp
                tasy_sparse_set.hpp
                tasy_identifier.hpp
                tasy_identifier_allocator.hpp
                tasy_inplace_vector.hpp
                tasy_inplace_string.hpp
                tasy_error.hpp
                tasy_path_utilities.hpp
                tasy_registry.hpp
                tasy_registrable.hpp

                tasy_chrono.hpp

                tasy_type_list.hpp
                tasy_type_traits.hpp
                tasy_tuple.hpp

                hamilton/tasy_vec.hpp
                hamilton/tasy_quaternion.hpp
                hamilton/tasy_spatial.hpp

                tasy_physics_debug_data.hpp
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            tasy_any_vector.cpp
            tasy_any_sparse_set.cpp
            tasy_sparse_set.cpp
            tasy_error.cpp
            
            tasy_export.hpp
            tasy_any_vector.hpp
            tasy_any_sparse_set.hpp
            tasy_sparse_set.hpp
            tasy_identifier.hpp
            tasy_identifier_allocator.hpp
            tasy_inplace_vector.hpp
            tasy_inplace_string.hpp
            tasy_error.hpp

            tasy_chrono.hpp

            tasy_type_list.hpp
            tasy_type_traits.hpp
            tasy_tuple.hpp

            hamilton/tasy_vec.hpp
            hamilton/tasy_quaternion.hpp
            hamilton/tasy_spatial.hpp

            tasy_physics_debug_data.hpp

    )
