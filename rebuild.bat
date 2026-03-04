@echo off
:: ===========================================
:: DELETE ALL TEMPORARY FOLDERS AND START FRESH
:: All dependencies src will be deleted
:: Dependencies will be fetched and compiled again
:: All bin, lib, tmp will be deleted
:: ===========================================

:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

:: -------------------------------------------
:: PATHS
:: -------------------------------------------
set "ROOT_DIR=%~dp0"

:: -------------------------------------------
:: DELETE ALL TEMPORARY FILES
:: -------------------------------------------
echo Deleting all temporary...

set "COMPILEDIR_SDL=%~dp0dependencies\SDL\src"
set "COMPILEDIR_FMOD=%~dp0dependencies\FMOD\src"
set "COMPILEDIR_BIN=%~dp0bin"
set "COMPILEDIR_LIB=%~dp0lib"
set "COMPILEDIR_TMP=%~dp0tmp"

:: Delete folders if they exist
if exist "%COMPILEDIR_SDL%" rmdir /s /q "%COMPILEDIR_SDL%"
if exist "%COMPILEDIR_FMOD%" rmdir /s /q "%COMPILEDIR_FMOD%"
if exist "%COMPILEDIR_BIN%" rmdir /s /q "%COMPILEDIR_BIN%"
if exist "%COMPILEDIR_LIB%" rmdir /s /q "%COMPILEDIR_LIB%"
if exist "%COMPILEDIR_TMP%" rmdir /s /q "%COMPILEDIR_TMP%"

echo Temporary files deleted.

:: -------------------------------------------
:: BUILD BATCH EXECUTION
:: -------------------------------------------

echo Executing BUILD...
 "%ROOT_DIR%\build.bat"

echo Rebuild done
ENDLOCAL
exit /b 0