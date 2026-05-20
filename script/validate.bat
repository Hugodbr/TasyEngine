@echo off
setlocal

:: check if we have 1st parameter
:: 1st parameter is the target platform (x64, x86)
if "%~1"=="" (
    echo Error: No target platform parameter is given . . .
    echo     Usage: validate.bat [platform] [configuration]
    echo     Example: validate.bat x64 Debug
    pause
    exit 1
)

if "%~2"=="" (
    echo Error: No configuration parameter is given . . .
    echo     Usage: validate.bat [platform] [configuration]
    echo     Example: validate.bat x64 Debug
    pause
    exit 1
)

:: now ensure that they match exactly the keywords (CASE SENSITIVE):
:: platform: x64, x86
:validate_match
if "%~1" == "x64" (
    set "PLATFORM=x64"
) else if "%~1" == "x86" (
    set "PLATFORM=x86"
) else (
    echo Error: Invalid platform parameter: %~1 . . .
    echo     Usage: validate.bat ^<x64 ^| x86^> ^<Debug ^| Release^>
    echo     Example: validate.bat x64 Debug
    pause
    exit 1
)

if "%~2" == "Debug" (
    set "CONFIG=Debug"
) else if "%~2" == "Release" (
    set "CONFIG=Release"
) else (
    echo Error: Invalid configuration parameter: %~2 . . .
    echo     Usage: validate.bat ^<x64 ^| x86^> ^<Debug ^| Release^>
    echo     Example: validate.bat x64 Debug
    pause
    exit 1
)

echo -- [validate.bat] Validated platform: %PLATFORM%
echo -- [validate.bat] Validated configuration: %CONFIG%