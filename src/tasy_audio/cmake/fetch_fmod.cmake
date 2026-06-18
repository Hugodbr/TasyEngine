include(FetchContent)
FetchContent_Declare(
    fmod_files_for_cmake_download
    GIT_REPOSITORY https://github.com/Eric11195/fmod_files_for_cmake_download.git
    GIT_TAG main
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    SYSTEM
)
FetchContent_MakeAvailable(fmod_files_for_cmake_download)
FetchContent_GetProperties(
    fmod_files_for_cmake_download
    SOURCE_DIR FMOD_SOURCE
)
set(FMOD_ROOT "${FMOD_SOURCE}/api" CACHE PATH "" FORCE)
# set(FMOD_ROOT "${CMAKE_CURRENT_LIST_DIR}/../fmod/api" CACHE PATH "")


add_library(fmod SHARED IMPORTED)


function(set_fmod_architecture out_fmod_architecture)
    if (${CMAKE_SIZEOF_VOID_P} EQUAL 8)
        set(${out_fmod_architecture} "x64" PARENT_SCOPE)
    elseif (${CMAKE_SIZEOF_VOID_P} EQUAL 4)
        set(${out_fmod_architecture} "x86" PARENT_SCOPE)
    else()
        message(WARNING "Unknown architecture, defaulting to x64. Please set FMOD_ROOT to the correct path for your architecture.")
        set(${out_fmod_architecture} "x64" PARENT_SCOPE)
    endif()
endfunction(set_fmod_architecture)

set(fmod_architecture "")
set_fmod_architecture(fmod_architecture)

set_target_properties(fmod PROPERTIES
    IMPORTED_IMPLIB "${FMOD_ROOT}/core/lib/${fmod_architecture}/fmod_vc.lib"
    IMPORTED_LOCATION "${FMOD_ROOT}/core/lib/${fmod_architecture}/fmod.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${FMOD_ROOT}/core/inc"
)


add_library(fmodstudio SHARED IMPORTED)

set_target_properties(fmodstudio PROPERTIES
    IMPORTED_IMPLIB "${FMOD_ROOT}/studio/lib/${fmod_architecture}/fmodstudio_vc.lib"
    IMPORTED_LOCATION "${FMOD_ROOT}/studio/lib/${fmod_architecture}/fmodstudio.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${FMOD_ROOT}/studio/inc"
)

function(fmod_copy_dlls target)
    if(WIN32)
        set(fmod_architecture "")
        set_fmod_architecture(fmod_architecture)
        add_custom_command(
            TARGET ${target}
            POST_BUILD
            COMMAND
                ${CMAKE_COMMAND} -E copy_if_different
                "${FMOD_ROOT}/core/lib/${fmod_architecture}/fmod.dll"
                $<IF:$<CONFIG:Debug>,${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG},${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}>
            COMMAND
                ${CMAKE_COMMAND} -E copy_if_different
                "${FMOD_ROOT}/studio/lib/${fmod_architecture}/fmodstudio.dll"
                $<IF:$<CONFIG:Debug>,${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG},${CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE}>
            COMMENT "Copying FMOD and FMOD Studio DLLs to output directory"
            USES_TERMINAL
        )
    endif()
endfunction()
