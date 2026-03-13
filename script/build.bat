@echo off
setlocal

set SOURCE_DIRECTORY="%~1"
set PLATFORM=%~2

cd "%~dp0"
call validate.bat %PLATFORM%

cd %SOURCE_DIRECTORY%
cmake --build --preset msvc-%PLATFORM%