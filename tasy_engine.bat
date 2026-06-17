@echo off
setlocal

echo ECStasy solution script

set architecture=x64
set SOURCE_DIRECTORY="%~dp0"

call "%~dp0build_debug_x64.bat" nopause
if errorlevel 1 ( echo ERROR: Debug build failed. & exit /b 1 )

call "%~dp0build_release_x64.bat" nopause
if errorlevel 1 ( echo ERROR: Release build failed. & exit /b 1 )

cd %SOURCE_DIRECTORY%
start .\tmp\msvc-%architecture%\ecstasy.sln

exit /b 0
