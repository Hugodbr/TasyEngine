@echo off
setlocal

echo ECStasy solution script

set architecture=x64
set SOURCE_DIRECTORY="%~dp0"

call "%~dp0build_debug_x64.bat" nopause
if errorlevel 1 ( echo ERROR: Debug build failed. & goto :end )

call "%~dp0build_release_x64.bat" nopause
if errorlevel 1 ( echo ERROR: Release build failed. & goto :end )

echo Have an ecstatic day sir.

:end
cd %SOURCE_DIRECTORY%
start .\tmp\msvc-%architecture%\ecstasy.sln

echo.
echo Press any key to exit . . .
pause >nul
