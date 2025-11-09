@echo off
REM Simple build script - No dependencies needed!

echo ================================================
echo   TRUE 3D HEX GAME - Quick Build
echo ================================================
echo.

REM Check for compiler
where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Found: MinGW/GCC
    goto BUILD_GCC
)

where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Found: MSVC
    goto BUILD_MSVC
)

echo ERROR: No C++ compiler found!
echo.
echo Please install one of:
echo   - MinGW: choco install mingw
echo   - Visual Studio with C++ tools
echo.
pause
exit /b 1

:BUILD_GCC
echo.
echo Building with G++...
echo.

if not exist "bin" mkdir bin

g++ -std=c++14 -O2 -Wall ^
    -I"include" -I"src/core" -I"src/ai" ^
    src/main_console.cpp ^
    src/core/HexGrid3D.cpp ^
    src/ai/AI3D.cpp ^
    src/ai/PathSearch3D.cpp ^
    -o bin/HexGame_Console.exe

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

goto SUCCESS

:BUILD_MSVC
echo.
echo Building with MSVC...
echo.

if not exist "bin" mkdir bin

cl /EHsc /std:c++17 /O2 /W4 ^
    /Iinclude /Isrc ^
    src/main_console.cpp ^
    src/core/HexGrid3D.cpp ^
    src/ai/AI3D.cpp ^
    src/ai/PathSearch3D.cpp ^
    /Fe:bin/HexGame_Console.exe

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

goto SUCCESS

:SUCCESS
echo.
echo ================================================
echo   BUILD SUCCESSFUL!
echo ================================================
echo.
echo Executable: bin\HexGame_Console.exe
echo.

set /p run="Run the game now? (y/n): "
if /i "%run%"=="y" (
    echo.
    echo Starting game...
    cd bin
    HexGame_Console.exe
    cd ..
)

pause
