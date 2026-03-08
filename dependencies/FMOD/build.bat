@echo off
SETLOCAL ENABLEDELAYEDEXPANSION

:: ==========================================
:: Directories
:: ==========================================
set "ROOTDIR=%~dp0"

IF NOT "%~1" == "" (
    IF EXIST "%~1" (
        IF EXIST "%~1\" (
            set "OUTDIR=%~1"
        ) ELSE (
            ECHO Error: Parameter path is incorrect . . .
		PAUSE
	    exit /b
        )
    ) ELSE (
        ECHO Error: Given path does not exist ...
    		PAUSE
	exit /b
    )
) ELSE (
    ECHO Error: No parameters are given . . .
    	PAUSE
	exit /b
)

echo FMOD using %OUTDIR% as base directory

set "SRC_DIR=%ROOTDIR%src\FMOD"
set "BIN_DIR=%OUTDIR%\bin"
set "LIB_DIR=%OUTDIR%\lib"

:: Platform to build
set "PLATFORM=x64"

:: ==========================================
:: Clone FMOD if needed
:: ==========================================
if not exist "%SRC_DIR%" (
    echo Cloning FMOD repository...
    if not exist "%ROOTDIR%src" mkdir "%ROOTDIR%src"
    git clone https://github.com/Eric11195/fmod_files_for_cmake_download.git "%SRC_DIR%"
    if %errorlevel% neq 0 (
        echo Git clone failed!
        exit /b 1
    )
)

:: ==========================================
:: Copy DLLs
:: ==========================================
if not exist "%BIN_DIR%\%PLATFORM%\Debug" mkdir "%BIN_DIR%\%PLATFORM%\Debug"
if not exist "%BIN_DIR%\%PLATFORM%\Release" mkdir "%BIN_DIR%\%PLATFORM%\Release"
copy /Y "%SRC_DIR%\api\core\lib\x64\fmodL.dll" "%BIN_DIR%\%PLATFORM%\Debug\"
copy /Y "%SRC_DIR%\api\core\lib\x64\fmod.dll" "%BIN_DIR%\%PLATFORM%\Release\"

echo Copied from "%SRC_DIR%\api\core\lib\x64\fmodL.dll" to "%BIN_DIR%\%PLATFORM%\Debug\"
echo Copied from "%SRC_DIR%\api\core\lib\x64\fmod.dll" to "%BIN_DIR%\%PLATFORM%\Release\"

:: ==========================================
:: Copy LIBs
:: ==========================================
if not exist "%LIB_DIR%\%PLATFORM%\Debug" mkdir "%LIB_DIR%\%PLATFORM%\Debug"
if not exist "%LIB_DIR%\%PLATFORM%\Release" mkdir "%LIB_DIR%\%PLATFORM%\Release"
copy /Y "%SRC_DIR%\api\core\lib\x64\fmodL_vc.lib" "%LIB_DIR%\%PLATFORM%\Debug\"
copy /Y "%SRC_DIR%\api\core\lib\x64\fmod_vc.lib" "%LIB_DIR%\%PLATFORM%\Release\"

echo Copied from "%SRC_DIR%\api\core\lib\x64\fmodL_vc.lib" to "%LIB_DIR%\%PLATFORM%\Debug\"
echo Copied from "%SRC_DIR%\api\core\lib\x64\fmod_vc.lib" to "%LIB_DIR%\%PLATFORM%\Release\"


popd

echo ================================
echo FMOD cloned successfully!
echo ================================

ENDLOCAL
exit /b 0