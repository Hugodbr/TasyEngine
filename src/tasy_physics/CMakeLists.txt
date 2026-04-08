cmake_minimum_required(VERSION 3.30)

project(tasy_physics)
    set(TASY_SOURCE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../..)

    include(FetchContent)
    FetchContent_Declare(
        tasy_compile_options
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_compile_options"
    )
    FetchContent_Declare(
        tasy_utility
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_utility"
    )
    FetchContent_Declare(
        tasy_ecs
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_ecs"
    )
    FetchContent_Declare(
        tasy_component
        SOURCE_DIR "${TASY_SOURCE_DIRECTORY}/src/tasy_component"
    )
    FetchContent_MakeAvailable(tasy_compile_options tasy_utility tasy_ecs tasy_component)

    include(cmake/fetch_physx.cmake)
    tasy_fetch_physx(
        OUT_PHYSX_COMPILE_DEFINITIONS physx_compile_definitions
        OUT_PHYSX_OUTPUT_DIRECTORY physx_output_directory
        OUT_PHYSX_INCLUDE_DIRECTORIES physx_include_directories
        OUT_PHYSX_LIBRARIES physx_libraries
    )

    add_library(${PROJECT_NAME})
    target_compile_definitions(
        ${PROJECT_NAME}
        PUBLIC
        ${physx_compile_definitions}
    )

    target_link_directories(
        ${PROJECT_NAME}
        PUBLIC
        "${physx_output_directory}"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE tasy_compile_options PUBLIC tasy_utility tasy_ecs tasy_component)
    target_link_libraries(
        ${PROJECT_NAME}
        LINK_PRIVATE
            ${physx_libraries}
    )

    target_include_directories(
        ${PROJECT_NAME}
        SYSTEM
        PUBLIC
        ${physx_include_directories}
    )

    target_sources(${PROJECT_NAME}
        PRIVATE
            backend/tasy_physics_engine.cpp
            backend/tasy_physics_callbacks.cpp
            frontend/tasy_physics_system.cpp
            frontend/tasy_physics_api.cpp
	        backend/types/tasy_physics_box_geometry.cpp
	        backend/types/tasy_physics_sphere_geometry.cpp
	        backend/types/tasy_physics_plane_geometry.cpp
	        backend/types/tasy_physics_capsule_geometry.cpp
        PUBLIC
            FILE_SET ${PROJECT_NAME}_headers
            TYPE HEADERS
            BASE_DIRS .
            FILES
                backend/tasy_physics_engine.hpp
                backend/tasy_physics_callbacks.hpp
                backend/tasy_physics_actor.hpp
                backend/types/tasy_physics_geometry.hpp
                backend/types/tasy_physics_box_geometry.hpp
                backend/types/tasy_physics_sphere_geometry.hpp
                backend/types/tasy_physics_plane_geometry.hpp
                backend/types/tasy_physics_capsule_geometry.hpp
                frontend/components/tasy_physics_colliders.hpp
                frontend/components/tasy_physics_collision_data.hpp
                frontend/components/tasy_physics_rigidbodies.hpp
                frontend/components/tasy_physics_sensors.hpp
                frontend/types/tasy_physics_force_modes.hpp
                frontend/types/tasy_physics_geometries.hpp
                frontend/world/tasy_physics_debug_data.hpp
                frontend/world/tasy_physics_worlds.hpp
                frontend/world/commands/tasy_physics_cmd_components.hpp
                frontend/world/commands/tasy_physics_cmd_forces.hpp
                frontend/world/commands/tasy_physics_cmd_changes.hpp
                frontend/tasy_physics_system.hpp
                frontend/tasy_physics_api.hpp
    )
    source_group(
        TREE ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            backend/tasy_physics_engine.cpp
            backend/tasy_physics_callbacks.cpp

	        backend/types/tasy_physics_box_geometry.cpp
	        backend/types/tasy_physics_sphere_geometry.cpp
	        backend/types/tasy_physics_plane_geometry.cpp
	        backend/types/tasy_physics_capsule_geometry.cpp

            frontend/tasy_physics_system.cpp
            frontend/tasy_physics_api.cpp
            
            backend/tasy_physics_engine.hpp
            backend/tasy_physics_actor.hpp

            backend/types/tasy_physics_geometry.hpp
            backend/types/tasy_physics_box_geometry.hpp
            backend/types/tasy_physics_sphere_geometry.hpp
            backend/types/tasy_physics_plane_geometry.hpp
            backend/types/tasy_physics_capsule_geometry.hpp
            
            frontend/components/tasy_physics_colliders.hpp
            frontend/components/tasy_physics_collision_data.hpp
            frontend/components/tasy_physics_rigidbodies.hpp
            frontend/components/tasy_physics_sensors.hpp
            frontend/types/tasy_physics_force_modes.hpp
            frontend/types/tasy_physics_geometries.hpp
            frontend/world/tasy_physics_debug_data.hpp
            frontend/world/tasy_physics_worlds.hpp
            frontend/world/commands/tasy_physics_cmd_components.hpp
            frontend/world/commands/tasy_physics_cmd_forces.hpp
            frontend/world/commands/tasy_physics_cmd_changes.hpp
            frontend/tasy_physics_system.hpp
            frontend/tasy_physics_api.hpp
    )

    if (WIN32)
        # only copy libraries that dont contain "_static" within them
        set(physx_libraries_to_copy "")
        foreach(physx_library IN LISTS physx_libraries)
            if (NOT physx_library MATCHES ".*_static.*")
                list(APPEND physx_libraries_to_copy ${physx_library})
            endif()
        endforeach()
        tasy_copy_physx_dlls(${PROJECT_NAME} "${physx_output_directory}" "${physx_libraries_to_copy}")
        tasy_copy_physx_pdbs(${PROJECT_NAME} "${physx_output_directory}" "${physx_libraries}")
    endif()