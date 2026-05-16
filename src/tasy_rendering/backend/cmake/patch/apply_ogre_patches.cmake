# apply_ogre_patches.cmake
# Called by FetchContent PATCH_COMMAND. Applies each patch only if not already applied,
# so re-configurations after the initial populate do not fail.
#
# Required variables (passed via -D):
#   GIT_EXEC     - path to git executable
#   SOURCE_DIR   - Ogre source directory (<SOURCE_DIR> placeholder)
#   PATCH_FILES  - semicolon-separated list of absolute patch file paths

foreach(patch IN LISTS PATCH_FILES)
    # --check succeeds only when the patch CAN still be applied (not yet applied).
    # If it fails, the changes are already present — skip.
    execute_process(
        COMMAND "${GIT_EXEC}" apply --check "${patch}"
        WORKING_DIRECTORY "${SOURCE_DIR}"
        RESULT_VARIABLE can_apply
        OUTPUT_QUIET
        ERROR_QUIET
    )
    if(NOT can_apply EQUAL 0)
        message(STATUS "Ogre patch already applied, skipping: ${patch}")
    else()
        message(STATUS "Applying Ogre patch: ${patch}")
        execute_process(
            COMMAND "${GIT_EXEC}" apply --whitespace=fix "${patch}"
            WORKING_DIRECTORY "${SOURCE_DIR}"
            RESULT_VARIABLE apply_result
        )
        if(NOT apply_result EQUAL 0)
            message(FATAL_ERROR "Failed to apply Ogre patch: ${patch}")
        endif()
    endif()
endforeach()
