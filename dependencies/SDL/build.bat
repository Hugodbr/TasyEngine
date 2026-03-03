@REM @echo off
@REM SETLOCAL ENABLEDELAYEDEXPANSION

:: ==========================================
:: Directories
:: ==========================================
set "ROOTDIR=%~dp0"
set "SRC_DIR=%ROOTDIR%src\SDL"
set "BIN_DIR=%ROOTDIR%..\..\bin"
set "LIB_DIR=%ROOTDIR%..\..\lib"

:: Platforms to build
set "PLATFORMS=x64"

:: ==========================================
:: Clone SDL3 if needed
:: ==========================================
if not exist "%SRC_DIR%" (
    echo Cloning SDL3 repository...
    if not exist "%ROOTDIR%src" mkdir "%ROOTDIR%src"
    git clone https://github.com/libsdl-org/SDL.git "%SRC_DIR%"
    if %errorlevel% neq 0 (
        echo Git clone failed!
        exit /b 1
    )

    :: ==========================================
    :: Checkout release
    :: ==========================================
    pushd "%SRC_DIR%"
    git fetch --all
    git checkout release-3.4.2
    if %errorlevel% neq 0 (
        echo Git checkout failed!
        popd
        exit /b 1
    )
    popd
)

:: ==========================================
:: Loop over platforms
:: ==========================================
for %%P in (%PLATFORMS%) do (

    :: Build folder per platform
    set "BUILD_DIR=%ROOTDIR%build_%%P"
    if not exist "!BUILD_DIR!" (
        mkdir "!BUILD_DIR!"
        pushd "!BUILD_DIR!"

        echo ================================
        echo Building SDL3 for %%P...
        echo ================================

        :: ==========================================
        :: Configure CMake
        :: ==========================================
        @REM cmake -S "%SRC_DIR%" -B "!BUILD_DIR!" -G "Ninja"
        cmake -S "%SRC_DIR%" -B "!BUILD_DIR!" -A %%P
        @REM -G "Visual Studio 17 2022"
        --preset sdl
        @REM -A %%P

        if errorlevel 1(
            echo Visual Studio failed Trying ninja
            cmake -S "%SRC_DIR%" -B "!BUILD_DIR!" -G "Ninja"
        )

        if errorlevel 1 (
            echo CMake configuration failed for %%P!
            popd
            exit /b 1
        )

        :: ==========================================
        :: Build Debug
        :: ==========================================
        cmake --build . --config Debug
        if errorlevel 1 (
            echo Debug build failed for %%P!
            popd
            exit /b 1
        )

        :: ==========================================
        :: Build Release
        :: ==========================================
        cmake --build . --config Release
        if errorlevel 1 (
            echo Release build failed for %%P!
            popd
            exit /b 1
        )
    )

    :: ==========================================
    :: Copy DLLs
    :: ==========================================
    if not exist "%BIN_DIR%\%%P\Debug" mkdir "%BIN_DIR%\%%P\Debug"
    if not exist "%BIN_DIR%\%%P\Release" mkdir "%BIN_DIR%\%%P\Release"
    copy /Y "!BUILD_DIR!\Debug\SDL3.dll" "%BIN_DIR%\%%P\Debug\"
    copy /Y "!BUILD_DIR!\Release\SDL3.dll" "%BIN_DIR%\%%P\Release\"

    :: ==========================================
    :: Copy LIBs
    :: ==========================================
    if not exist "%LIB_DIR%\%%P\Debug" mkdir "%LIB_DIR%\%%P\Debug"
    if not exist "%LIB_DIR%\%%P\Release" mkdir "%LIB_DIR%\%%P\Release"
    copy /Y "!BUILD_DIR!\Debug\SDL3.lib" "%LIB_DIR%\%%P\Debug\"
    copy /Y "!BUILD_DIR!\Release\SDL3.lib" "%LIB_DIR%\%%P\Release\"

    popd
)

echo ================================
echo SDL3 built successfully for all platforms!
echo ================================

ENDLOCAL
exit /b 0