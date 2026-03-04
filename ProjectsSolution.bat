@echo off
:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

:: ===========================================
:: Visual Studio Community environment
:: ===========================================
call "%ProgramFiles%\Microsoft Visual Studio\2026\Community\Common7\Tools\VsDevCmd.bat"

if errorlevel 1 (
    echo ERROR: Could not load Visual Studio environment.
    echo You need to use Visual Studio Community 2026
    pause
    exit /b 1
)

:: -------------------------------------------
:: PATHS
:: -------------------------------------------
:: %~dp0 => Directory where .bat is
set "SOLUTION=%~dp0Tasy_Engine.slnx"

if not exist "%SOLUTION%" (
    echo ERROR: Solution not found: %SOLUTION%
    pause
    exit /b 1
)

:: Platform to build
set "PLATFORM=x64"

:: Configurations to build
set CONFIGS=Debug Release

:: ========================================
:: CLEAN AND BUILD
:: ========================================
for %%C in (%CONFIGS%) do (

    echo.
    echo ================================
    echo Cleaning %%C...
    echo ================================

    msbuild "%SOLUTION%" ^
        /p:Configuration=%%C ^
        /p:Platform=%PLATFORM% ^
        /m ^
        /t:Clean

    if errorlevel 1 (
        echo Clean failed for %%C!
        exit /b 1
    )

    echo.
    echo ================================
    echo Building %%C...
    echo ================================

    msbuild "%SOLUTION%" ^
        /p:Configuration=%%C ^
        /p:Platform=%PLATFORM% ^
        /m ^
        /t:Build

    if errorlevel 1 (
        echo Build failed for %%C!
        exit /b 1
    )

)

echo ================================
echo Solution built successfully!
echo ================================

ENDLOCAL
exit /b 0
