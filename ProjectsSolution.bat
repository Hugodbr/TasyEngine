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

:: ===========================================
:: Visual Studio Community environment
:: ===========================================
call "%ProgramFiles%\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat"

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

set

:: Configurations to build
set CONFIGS=Debug Release

echo BaseBuildDir for tasy_engine will be set to %OUTDIR%
echo This decides where to put the lib, tmp and bin folders
PAUSE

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
	/p:BaseBuildDir=%OUTDIR% ^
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
	/p:BaseBuildDir=%OUTDIR% ^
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
