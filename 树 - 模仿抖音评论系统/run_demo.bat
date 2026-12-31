@echo off
rem One-click launcher for the comment system demo.
rem Keeps the window open after the program exits so you can read the output.

chcp 65001 >nul
cd /d "%~dp0"

if not exist "comments.exe" (
    echo [INFO] comments.exe not found, building it now ...
    call build.bat
    if errorlevel 1 (
        echo [ERROR] build failed.
        pause
        exit /b 1
    )
)

echo Running comments.exe ...
echo.
comments.exe

echo.
echo --- program exited ---
pause
