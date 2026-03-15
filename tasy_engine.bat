@echo off
setlocal

echo ECStasy solution script
set architecture_input=

if "%1" == "" (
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