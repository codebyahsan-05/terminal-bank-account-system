@echo off
REM Build script for Bank Account System - Static Linking
REM Creates a portable Windows executable

echo Building statically linked executable...
echo.

REM Check if g++ is available
where g++ >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ not found! Please install MinGW or MSYS2.
    echo.
    pause
    exit /b 1
)

REM Compile with static linking and optimizations
REM Flags: -std=c++17 (C++17 standard), -Wall -Wextra -pedantic (warnings),
REM        -O3 (optimization), -static (static linking), 
REM        -static-libgcc -static-libstdc++ (static standard libraries)
g++ -std=c++17 -Wall -Wextra -pedantic -O3 -static -static-libgcc -static-libstdc++ -o bank-account-system-static.exe main.cpp

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo ========================================
    echo.
    echo Created: bank-account-system-static.exe
    echo.
    echo This executable is fully portable and can be run on any Windows machine
    echo without requiring any additional DLLs or runtime libraries.
    echo.
) else (
    echo.
    echo ========================================
    echo Build failed!
    echo ========================================
    echo.
)

pause


