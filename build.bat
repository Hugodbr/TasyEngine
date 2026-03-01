@echo off

:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

:: -------------------------------------------
:: PATHS
:: -------------------------------------------
:: %~dp0 => Diredctory where .bat is

:: COMPILEDIR_SDL => Diredctory where SDL .bat is
set "COMPILEDIR_SDL=%~dp0dependencies\SDL"
set "COMPILEDIR_FMOD=%~dp0dependencies\FMOD"

:: -------------------------------------------
:: BATCH EXECUTION
:: -------------------------------------------

echo Executing SDL...
call "%COMPILEDIR_SDL%\build.bat"

echo Executing FMOD...
call "%COMPILEDIR_FMOD%\build.bat"

echo All process done
ENDLOCAL
exit /b 0