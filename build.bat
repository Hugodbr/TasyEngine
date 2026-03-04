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
set "COMPILEDIR_OGRE=%~dp0dependencies\OGRE"

:: -------------------------------------------
:: BATCH EXECUTION
:: -------------------------------------------

echo Executing SDL...
call "%COMPILEDIR_SDL%\build.bat"

echo Executing FMOD...
call "%COMPILEDIR_FMOD%\build.bat"

echo Executing OGRE...
call "%COMPILEDIR_OGRE%\build.bat"

:: echo Executing Tasy_Engine Solution
:: call "%~dp0ProjectsSolution.bat"

echo All process done
ENDLOCAL
exit /b 0