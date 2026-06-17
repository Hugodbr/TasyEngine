@echo off
setlocal

set SOURCE_DIRECTORY="%~1"
set PLATFORM=%~2
set CONFIG=%~3

cd "%~dp0"
call .\validate.bat %PLATFORM% %CONFIG%

cd %SOURCE_DIRECTORY%
cmake --build --preset msvc-%PLATFORM% --config %CONFIG%