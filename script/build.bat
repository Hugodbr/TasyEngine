@echo off
setlocal

set SOURCE_DIRECTORY="%~1"
set CONFIGURATION=%~2
set PLATFORM=%~3

cd "%~dp0"
call validate.bat %CONFIGURATION% %PLATFORM%

cd %SOURCE_DIRECTORY%
cmake --build --preset msvc-%CONFIGURATION%-%PLATFORM%