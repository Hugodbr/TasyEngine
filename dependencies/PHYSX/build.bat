@echo off
SETLOCAL ENABLEDELAYEDEXPANSION

:: ==========================================
:: Directories
:: ==========================================
set "ROOTDIR=%~dp0"


set "SRC_DIR=%ROOTDIR%src"
set "BIN_DIR=%OUTDIR%\bin"
set "LIB_DIR=%OUTDIR%\lib"

:: Platforms to build
set "PLATFORMS=x64"

:: ==========================================
:: Clone PHYSX if needed
:: ==========================================
if not exist "%SRC_DIR%" (
    echo Cloning PHYSX repository...
    if not exist "%ROOTDIR%src" mkdir "%ROOTDIR%src"
    git clone https://github.com/NVIDIA-Omniverse/PhysX.git "%SRC_DIR%"
    if %errorlevel% neq 0 (
        echo Git clone failed!
        exit /b 1
    )

    :: ==========================================
    :: Checkout release
    :: ==========================================
    pushd "%SRC_DIR%"
    git fetch --all
    git checkout 107.3-physx-5.6.1
    if %errorlevel% neq 0 (
        echo Git checkout failed!
        popd
        exit /b 1
    )
    popd
)

@REM :: ==========================================
@REM :: Loop over platforms
@REM :: ==========================================
@REM for %%P in (%PLATFORMS%) do (

@REM     :: Build folder per platform
@REM     set "BUILD_DIR=%ROOTDIR%build_%%P"
@REM     if not exist "!BUILD_DIR!" (
@REM         mkdir "!BUILD_DIR!"
@REM         pushd "!BUILD_DIR!"

@REM         echo ================================
@REM         echo Building PHYSX for %%P...
@REM         echo ================================

@REM         :: ==========================================
@REM         :: Configure CMake
@REM         :: ==========================================
@REM         cmake -S "%SRC_DIR%" -B "!BUILD_DIR!" -A %%P

@REM         if errorlevel 1 (
@REM             echo CMake configuration failed for %%P!
@REM             popd
@REM             exit /b 1
@REM         )

@REM         :: ==========================================
@REM         :: Build Debug
@REM         :: ==========================================
@REM         cmake --build . --config Debug
@REM         if errorlevel 1 (
@REM             echo Debug build failed for %%P!
@REM             popd
@REM             exit /b 1
@REM         )

@REM         :: ==========================================
@REM         :: Build Release
@REM         :: ==========================================
@REM         cmake --build . --config Release
@REM         if errorlevel 1 (
@REM             echo Release build failed for %%P!
@REM             popd
@REM             exit /b 1
@REM         )
@REM     )

@REM     :: ==========================================
@REM     :: Copy DLLs
@REM     :: ==========================================
@REM     @REM if not exist "%BIN_DIR%\%%P\Debug" mkdir "%BIN_DIR%\%%P\Debug"
@REM     @REM if not exist "%BIN_DIR%\%%P\Release" mkdir "%BIN_DIR%\%%P\Release"
@REM     @REM copy /Y "!BUILD_DIR!\Debug\SDL3.dll" "%BIN_DIR%\%%P\Debug\"
@REM     @REM copy /Y "!BUILD_DIR!\Release\SDL3.dll" "%BIN_DIR%\%%P\Release\"

@REM     :: ==========================================
@REM     :: Copy LIBs
@REM     :: ==========================================
@REM     @REM if not exist "%LIB_DIR%\%%P\Debug" mkdir "%LIB_DIR%\%%P\Debug"
@REM     @REM if not exist "%LIB_DIR%\%%P\Release" mkdir "%LIB_DIR%\%%P\Release"
@REM     @REM copy /Y "!BUILD_DIR!\Debug\SDL3.lib" "%LIB_DIR%\%%P\Debug\"
@REM     @REM copy /Y "!BUILD_DIR!\Release\SDL3.lib" "%LIB_DIR%\%%P\Release\"

@REM     popd
@REM )

echo ================================
echo PHYSX built successfully for all platforms!
echo ================================

ENDLOCAL
exit /b 0