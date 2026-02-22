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
set(FMOD_ROOT "${FMOD_SOURCE}/api" CACHE PATH "")
message(STATUS "[DEBUG] FMOD_ROOT: ${FMOD_ROOT}")
# set(FMOD_ROOT "${CMAKE_CURRENT_LIST_DIR}/../fmod/api" CACHE PATH "")


add_library(fmod SHARED IMPORTED)

set_target_properties(fmod PROPERTIES
    IMPORTED_IMPLIB "${FMOD_ROOT}/core/lib/x64/fmod_vc.lib"
    IMPORTED_LOCATION "${FMOD_ROOT}/core/lib/x64/fmod.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${FMOD_ROOT}/core/inc"
)


add_library(fmodstudio SHARED IMPORTED)

set_target_properties(fmodstudio PROPERTIES
    IMPORTED_IMPLIB "${FMOD_ROOT}/studio/lib/x64/fmodstudio_vc.lib"
    IMPORTED_LOCATION "${FMOD_ROOT}/studio/lib/x64/fmodstudio.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${FMOD_ROOT}/studio/inc"
)

function(fmod_copy_dlls target)
    if(WIN32)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${FMOD_ROOT}/core/lib/x64/fmod.dll"
            $<TARGET_FILE_DIR:${target}>
        )

        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${FMOD_ROOT}/studio/lib/x64/fmodstudio.dll"
            $<TARGET_FILE_DIR:${target}>
        )
    endif()
endfunction()
