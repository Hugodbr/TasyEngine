@echo off
setlocal

echo ECStasy solution script

set architecture=x64
set SOURCE_DIRECTORY="%~dp0"

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%

cd %SOURCE_DIRECTORY%
start .\tmp\msvc-%architecture%\ecstasy.sln

exit /b 0
