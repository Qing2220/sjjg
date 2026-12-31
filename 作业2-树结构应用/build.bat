@echo off
rem Build script for the comment system demo.
rem NOTE: keep this file ASCII-only. The source file has a Chinese name, so we
rem locate it with a wildcard instead of writing the name into the script.
rem All paths are relative to this folder on purpose: MinGW cannot create an
rem output file whose absolute path contains non-ASCII characters.

setlocal
set "LOCAL_MINGW=C:\Users\ASUS\.workbuddy\tools\mingw64\mingw64\bin"
if exist "%LOCAL_MINGW%\gcc.exe" set "PATH=%LOCAL_MINGW%;%PATH%"

where gcc >nul 2>&1
if errorlevel 1 (
    echo [ERROR] gcc not found.
    echo         Install MinGW-w64, or compile with Dev-C++ / VS Code.
    exit /b 1
)

cd /d "%~dp0"

set "SRC="
for %%f in (*.c) do set "SRC=%%f"
if not defined SRC (
    echo [ERROR] no .c file found next to this script.
    exit /b 1
)

echo Source : %SRC%
echo Compiling ...
gcc -Wall -Wextra -std=c99 "%SRC%" -o comments.exe
if errorlevel 1 (
    echo [FAILED] compilation failed.
    exit /b 1
)

echo [OK] comments.exe generated.
endlocal
