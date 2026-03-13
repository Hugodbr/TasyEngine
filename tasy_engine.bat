@echo off
setlocal

echo ECStasy solution script
echo Enter the target architecture: 
echo   available: x64,   x86   
set /p architecture_input=":"
set architecture=x%architecture_input:~-2%

set SOURCE_DIRECTORY="%~dp0\src\game_example\"
cd "%~dp0"
if "%architecture_input%" == "" (
    call .\script\validate.bat
) else (
    call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
)

:: TODO: let us choose if build the game_example project or the tasy_engine project
cd %SOURCE_DIRECTORY%
start .\cbuild\msvc-%architecture%\game_example.sln

exit /b 0