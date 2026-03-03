@echo off
:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

:: ===========================================
:: Visual Studio Community Config and Tools
:: ===========================================
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"

:: -------------------------------------------
:: PATHS
:: -------------------------------------------
:: %~dp0 => Directory where .bat is
set "PROJECT=%~dp0ogre_main_loop.vcxproj"

:: Platform to build
set "PLATFORM=x64"

:: -------------------------------------------
:: CONFIGURATIONS
:: -------------------------------------------
for %%C in (Debug Release) do (

    echo ================================
    echo Building %%C...
    echo ================================

    msbuild "%PROJECT%" ^
     /p:Configuration=%%C ^
     /p:Platform=%PLATFORM% ^
     /m

    if errorlevel 1 (
        echo Build failed in %%C!
        exit /b 1
    )
)

echo ================================
echo Ogre Main Loop Example built successfully!
echo ================================

ENDLOCAL
exit /b 0
