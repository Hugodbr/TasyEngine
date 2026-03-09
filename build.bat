@echo off

:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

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
:: PATHS
:: -------------------------------------------
:: %~dp0 => Diredctory where .bat is

:: COMPILEDIR_SDL => Diredctory where SDL .bat is
set "COMPILEDIR_SDL=%~dp0dependencies\SDL"
set "COMPILEDIR_FMOD=%~dp0dependencies\FMOD"
set "COMPILEDIR_OGRE=%~dp0dependencies\OGRE"
set "COMPILEDIR_LUA=%~dp0dependencies\LUA"
set "COMPILEDIR_SOL3=%~dp0dependencies\SOL3"

:: -------------------------------------------
:: BATCH EXECUTION
:: -------------------------------------------

echo Executing SDL...
call "%COMPILEDIR_SDL%\build.bat" %OUTDIR%

echo Executing FMOD...
call "%COMPILEDIR_FMOD%\build.bat" %OUTDIR%

echo Executing OGRE...
call "%COMPILEDIR_OGRE%\build.bat" %OUTDIR%

echo Executing LUA...
call "%COMPILEDIR_LUA%\build.bat" %OUTDIR%

echo Executing SOL3...
call "%COMPILEDIR_SOL3%\build.bat" %OUTDIR%

echo Executing Tasy_Engine Solution
call "%~dp0ProjectsSolution.bat" %OUTDIR%

echo All process done
ENDLOCAL

PAUSE

exit /b 0