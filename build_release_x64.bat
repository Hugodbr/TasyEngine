@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% x64
if errorlevel 1 goto :end

cd "%~dp0"
call .\script\build.bat %SOURCE_DIRECTORY% x64 Release

:end
if /I "%~1"=="nopause" goto :eof
echo.
echo Press any key to exit...
pause >nul
