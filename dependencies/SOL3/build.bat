@echo off
SETLOCAL ENABLEDELAYEDEXPANSION
set "ROOT_DIR=%~dp0"
set "SRC_DIR=%ROOT_DIR%src"

echo --- Fetching SOL3 ---
IF NOT EXIST "%SRC_DIR%" (
    echo Cloning SOL3 repository...
    git clone https://github.com/ThePhD/sol2.git "%SRC_DIR%"
) ELSE (
    echo SOL3 already exists. Pulling latest...
    cd "%SRC_DIR%"
    git pull
    cd "%ROOT_DIR%"
)
exit /b 0