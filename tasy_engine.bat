@echo off
setlocal

echo ECStasy solution script
echo Enter the target architecture: 
echo   available: x[64],   x[86]   
set /p architecture_input=":"
set architecture=x%architecture_input%

set SOURCE_DIRECTORY="%~dp0\src\game_example\"
cd "%~dp0"
if "%architecture_input%" == "" (
    call .\script\validate.bat
) else (
    call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
)

cd "%~dp0"
start .\cbuild\msvc-%architecture%\tasy_engine.sln

exit /b 0