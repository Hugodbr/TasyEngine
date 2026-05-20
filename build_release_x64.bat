@echo off
setlocal

where winget >nul 2>&1
if errorlevel 0 (
    @REM winget install --id=Microsoft.VisualStudio.2022.BuildTools -e --source=winget
    @REM winget install --id=Kitware.CMake -e --source=winget
    @REM winget install --id=Git.Git -e --source=winget
    @REM winget install --id=Python.Python.3 -e --source=winget
) else (
    echo Winget is not installed. Please install the required dependencies manually.
)

set SOURCE_DIRECTORY="%~dp0"

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% x64

:: TODO: specify Debug or Release build
cd "%~dp0"
call .\script\build.bat %SOURCE_DIRECTORY% x64 Release