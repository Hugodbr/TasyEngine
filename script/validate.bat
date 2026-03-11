@echo off
setlocal

:: check if we have 1st and 2nd parameters
:: 1st parameter is the configuration (debug, release)
:: 2nd parameter is the target platform (x64, x86)
if "%~1" == "" (
    echo "Error: No configuration parameter is given . . ."
    echo "Usage: configure.bat [configuration] [platform]"
    echo "Example: configure.bat debug x64"
    PAUSE
    exit /b
)
if "%~2" == "" (
    echo "Error: No platform parameter is given . . ."
    echo "Usage: configure.bat [configuration] [platform]"
    echo "Example: configure.bat debug x64"
    PAUSE
    exit /b
)


:: now ensure that they match exactly the keywords (CASE SENSITIVE):
:: configuration: debug, release
:: platform: x64, x86
if "%~1" == "debug" (
    set "CONFIGURATION=debug"
) else if "%~1" == "release" (
    set "CONFIGURATION=release"
) else (
    echo "Error: Invalid configuration parameter: %~1 . . ."
    echo "Usage: configure.bat <debug | release> [platform]"
    echo "Example: configure.bat debug x64"
    PAUSE
    exit /b
)

if "%~2" == "x64" (
    set "PLATFORM=x64"
) else if "%~2" == "x86" (
    set "PLATFORM=x86"
) else (
    echo "Error: Invalid platform parameter: %~2 . . ."
    echo "Usage: configure.bat [configuration] <x64 | x86>"
    echo "Example: configure.bat debug x64"
    PAUSE
    exit /b
)

echo Configuration: %CONFIGURATION%
echo Platform: %PLATFORM%