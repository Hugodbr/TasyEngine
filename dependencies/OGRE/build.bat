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

echo OGRE using %OUTDIR% as out directory

set "SRC_DIR=%ROOTDIR%src\OGRE"
set "BIN_DIR=%OUTDIR%\bin"
set "LIB_DIR=%OUTDIR%\lib"

:: Platforms to build
set "PLATFORMS=x64"

:: ==========================================
:: Clone OGRE if needed
:: ==========================================
if not exist "%SRC_DIR%" (
    echo Cloning OGRE repository...
    if not exist "%ROOTDIR%src" mkdir "%ROOTDIR%src"
    git clone https://github.com/OGRECave/ogre.git "%SRC_DIR%"
    if %errorlevel% neq 0 (
        echo Git clone failed!
        exit /b 1
    )

    :: ==========================================
    :: Checkout release
    :: ==========================================
    pushd "%SRC_DIR%"
    git fetch --all
    git checkout v14.5.2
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
        echo Building OGRE for %%P...
        echo ================================

        :: ==========================================
        :: Configure CMake
        :: ==========================================
        cmake -S "%SRC_DIR%" -B "!BUILD_DIR!" -A %%P ^
            -DOGRE_BITES_NATIVE_DIALOG=OFF ^
            -DOGRE_BITES_STATIC_PLUGINS=OFF ^
            -DOGRE_BUILD_COMPONENT_BITES=ON ^
            -DOGRE_BUILD_COMPONENT_BULLET=OFF ^
            -DOGRE_BUILD_COMPONENT_MESHLODGENERATOR=OFF ^
            -DOGRE_BUILD_COMPONENT_OVERLAY_IMGUI=ON ^
            -DOGRE_BUILD_COMPONENT_PAGING=OFF ^
            -DOGRE_BUILD_COMPONENT_PROPERTY=OFF ^
            -DOGRE_BUILD_COMPONENT_TERRAIN=OFF ^
            -DOGRE_BUILD_COMPONENT_VOLUME=ON ^
            -DOGRE_BUILD_DEPENDENCIES=OFF ^
            -DOGRE_BUILD_PLUGIN_ASSIMP=OFF ^
            -DOGRE_BUILD_PLUGIN_BSP=OFF ^
            -DOGRE_BUILD_PLUGIN_DOT_SCENE=OFF ^
            -DOGRE_BUILD_PLUGIN_GLSLANG=OFF ^
            -DOGRE_BUILD_PLUGIN_RSIMAGE=OFF ^
            -DOGRE_BUILD_PLUGIN_STBI=ON ^
            -DOGRE_BUILD_RENDERSYSTEM_D3D11=OFF ^
            -DOGRE_BUILD_RENDERSYSTEM_GLES2=OFF ^
            -DOGRE_BUILD_RENDERSYSTEM_D3D9=OFF ^
            -DOGRE_BUILD_RENDERSYSTEM_TINY=OFF ^
            -DOGRE_BUILD_RENDERSYSTEM_VULKAN=OFF ^
            -DOGRE_BUILD_SAMPLES=ON ^
            -DOGRE_BUILD_BUILD_TESTS=OFF ^
            -DOGRE_BUILD_BUILD_TOOLS=OFF ^
            -DOGRE_CONFIG_ENABLE_QUAD_BUFFER_STEREO=OFF ^
            -DOGRE_INSTALL_DEPENDENCIES=OFF ^
            -DOGRE_INSTALL_DOCS=OFF ^
            -DOGRE_INSTALL_SAMPLES=ON ^
            -DOGRE_INSTALL_TOOLS=OFF ^
            -DOGRE_INSTALL_VSPROPS=OFF ^
            -DOGRE_NODELESS_POSITIONING=OFF ^
            -DOGRE_STATIC=OFF ^
            -DOGRE_BUILD_COMPONENT_OVERLAY=ON ^
            -DOGRE_BUILD_COMPONENT_RTSHADERSYSTEM=ON ^
            -DOGRE_BUILD_PLUGIN_OCTREE=OFF ^
            -DOGRE_BUILD_PLUGIN_PCZ=OFF ^
            -DOGRE_BUILD_PLUGIN_PFX=OFF ^
            -DOGRE_BUILD_RENDERSYSTEM_GL3PLUS=ON ^
            -DOGRE_BUILD_RTSHADERSYSTEM_SHADERS=ON ^
            -DOGRE_CONFIG_FILESYSTEM_UNICODE=ON ^
            -DOGRE_COPY_DEPENDENCIES=ON ^
            -DOGRE_ENABLE_PRECOMPILES_HEADERS=ON ^
            -DOGRE_INSTALL_PDB=ON ^
            -DOGRE_PROJECT_FOLDERS=ON ^

        :: ==========================================
        :: Build Debug/Release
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

    xcopy /y /s "!BUILD_DIR!\bin\debug\*.dll" "%BIN_DIR%\%%P\Debug\"
    xcopy /y /s "!BUILD_DIR!\bin\release\*.dll" "%BIN_DIR%\%%P\Release\"

    :: ==========================================
    :: Copy LIBs
    :: ==========================================
    if not exist "%LIB_DIR%\%%P\Debug" mkdir "%LIB_DIR%\%%P\Debug"
    if not exist "%LIB_DIR%\%%P\Release" mkdir "%LIB_DIR%\%%P\Release"

    xcopy /y /s "!BUILD_DIR!\lib\Debug\*.lib" "%LIB_DIR%\%%P\Debug\"
    xcopy /y /s "!BUILD_DIR!\lib\Release\*.lib" "%LIB_DIR%\%%P\Release\"

    :: ==========================================
    :: Copy cfgs
    :: ==========================================
    :: plugins.cfg
    if exist "!BUILD_DIR!\bin\release\plugins.cfg" (
        xcopy /y /s "!BUILD_DIR!\bin\release\plugins.cfg" "%BIN_DIR%\%%P\Release\"
    )
    if exist "!BUILD_DIR!\bin\debug\plugins.cfg" (
        xcopy /y /s "!BUILD_DIR!\bin\debug\plugins.cfg" "%BIN_DIR%\%%P\Debug\"
    )

    :: resources.cfg
    if exist "!BUILD_DIR!\bin\release\resources.cfg" (
        xcopy /y /s "!BUILD_DIR!\bin\release\resources.cfg" "%BIN_DIR%\%%P\Release\"
    )
    if exist "!BUILD_DIR!\bin\debug\resources.cfg" (
        xcopy /y /s "!BUILD_DIR!\bin\debug\resources.cfg" "%BIN_DIR%\%%P\Debug\"
    )
)

echo ================================
echo OGRE built successfully!
echo ================================

ENDLOCAL
exit /b 0