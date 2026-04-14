@echo off
setlocal

echo ECStasy solution script

where winget >nul 2>&1
if errorlevel 0 (
    @REM winget install --id=Microsoft.VisualStudio.2022.BuildTools -e --source=winget
    @REM winget install --id=Kitware.CMake -e --source=winget
    @REM winget install --id=Git.Git -e --source=winget
    @REM winget install --id=Python.Python.3.0 -e --source=winget
) else (
    echo Winget is not installed. Please install the required dependencies manually.
)

set architecture_input=

if "%1" == "" (
    @REM :: White text on default background
    @REM COLOR 0F
    @REM echo "COLOR = ok"
    @REM :: RED text on default background
    @REM COLOR 0C
    @REM echo "COLOR = deprecated" 

    echo Enter the target architecture: 
    echo   available: x64,   x86   
    set /p architecture_input=":"
) else (
    set architecture_input=%1
)
set architecture=x%architecture_input:~-2%

set SOURCE_DIRECTORY="%~dp0"
cd "%~dp0"
if "%architecture_input%" == "" (
    call .\script\validate.bat
) else (
    call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
)

:: TODO: let us choose if build the game_example project or the tasy_engine project
cd %SOURCE_DIRECTORY%
start .\cbuild\msvc-%architecture%\ecstasy.sln

exit /b 0