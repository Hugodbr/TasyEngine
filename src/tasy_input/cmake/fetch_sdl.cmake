include(FetchContent)

# tasy_input only opens a window and reads keyboard/mouse events through it (see
# tasy_input.cpp: SDL_Init(SDL_INIT_EVENTS), SDL_CreateWindow*, SDL_PollEvent,
# SDL_GetMouseState). SDL_VIDEO is the only subsystem that's actually load-bearing;
# the rest below are unused (audio goes through FMOD, not SDL) and just add build
# time and DLL size if left at their default-on state.
set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
# Builds the SDL3_test helper static lib (assert/fuzzer/harness code for SDL's own
# test suite). Defaults to ON unconditionally, independent of SDL_TESTS. We never
# link SDL3::SDL3_test, so it's pure waste.
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    sdl
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.4
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
    SYSTEM
)

FetchContent_MakeAvailable(sdl)