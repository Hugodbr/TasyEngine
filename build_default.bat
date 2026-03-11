@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0\src\game_example\"

cd "%~dp0"
call .\configure_default.bat

cd "%~dp0"
call .\script\build.bat %SOURCE_DIRECTORY% debug x64