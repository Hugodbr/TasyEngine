@echo off
SETLOCAL ENABLEDELAYEDEXPANSION
set "ROOT_DIR=%~dp0"
set "SRC_DIR=%ROOT_DIR%src"
set "BUILD_DIR=%ROOT_DIR%build_x64"

echo --- Fetching and Building LUA ---
IF NOT EXIST "%SRC_DIR%" (
    echo Cloning LUA repository...
    git clone https://github.com/lua/lua.git "%SRC_DIR%"
)

IF NOT EXIST "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
)

cd "%BUILD_DIR%"
:: Aquí llamáis a CMake o a MSBuild para compilar Lua, igual que hacéis con SDL
:: cmake ../src -G "Visual Studio 17 2022" -A x64
:: msbuild Lua.sln /p:Configuration=Release /p:Platform=x64

:: Una vez compilado, copiáis los .lib a la carpeta lib/ general
:: copy "Release\lua.lib" "%~1\lib\x64\Release\"

cd "%ROOT_DIR%"
exit /b 0