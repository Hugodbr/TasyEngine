@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% x64

:: TODO: specify Debug or Release build
cd "%~dp0"
call .\script\build.bat %SOURCE_DIRECTORY% x64