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

IF NOT "%~1" == "" (
    IF EXIST "%~1" (
        IF EXIST "%~1\" (
            set "OUTDIR=%~1"
        ) ELSE (
            ECHO Error: Parameter path is incorrect . . . Using current dir as OUTDIR
            set "OUTDIR=%~dp0"
        )
    ) ELSE (
        ECHO Error: Given path does not exist ... Using current dir as OUTDIR
        set "OUTDIR=%~dp0"
    )
) ELSE (
    ECHO Error: No parameters are given . . . Using current dir as OUTDIR
    set "OUTDIR=%~dp0"
)

:: -------------------------------------------
:: DELETE ALL TEMPORARY FILES
:: -------------------------------------------
echo Deleting all temporary...

set "COMPILEDIR_SDL=%~dp0dependencies\SDL\src"
set "COMPILEDDIR_SDL=%~dp0dependencies\SDL\src"
set "COMPILEDIR_FMOD=%~dp0dependencies\FMOD\src"
set "COMPILEDIR_LUA=%~dp0dependencies\LUA\src"
set "COMPILEDIR_SOL3=%~dp0dependencies\SOL3\src"
set "COMPILEDIR_BIN=%~dp0bin"
set "COMPILEDIR_LIB=%~dp0lib"
set "COMPILEDIR_TMP=%~dp0tmp"

:: Delete folders if they exist
if exist "%COMPILEDIR_SDL%" rmdir /s /q "%COMPILEDIR_SDL%"
if exist "%COMPILEDDIR_SDL%" rmdir /s /q "%COMPILEDDIR_SDL%"
if exist "%COMPILEDIR_FMOD%" rmdir /s /q "%COMPILEDIR_FMOD%"
if exist "%COMPILEDIR_LUA%" rmdir /s /q "%COMPILEDIR_LUA%"
if exist "%COMPILEDIR_SOL3%" rmdir /s /q "%COMPILEDIR_SOL3%"
if exist "%COMPILEDIR_BIN%" rmdir /s /q "%COMPILEDIR_BIN%"
if exist "%COMPILEDIR_LIB%" rmdir /s /q "%COMPILEDIR_LIB%"
if exist "%COMPILEDIR_TMP%" rmdir /s /q "%COMPILEDIR_TMP%"

echo Temporary files deleted.

:: -------------------------------------------
:: BUILD BATCH EXECUTION
:: -------------------------------------------

echo Executing BUILD...
call "%ROOT_DIR%\build.bat" %OUTDIR%

echo Rebuild done
ENDLOCAL
exit /b 0