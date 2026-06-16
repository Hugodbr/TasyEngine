@echo off
setlocal

set SOURCE_DIRECTORY="%~1"
set PLATFORM=%~2

cd "%~dp0"
call .\validate.bat %PLATFORM% Debug

cd %SOURCE_DIRECTORY%
cmake --preset msvc-%PLATFORM%
