@echo off
REM Build Windows 3D Hex Game with GDI renderer

echo ================================================
echo   TRUE 3D HEX GAME - Windows GDI Build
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
echo Please install MinGW or Visual Studio with C++ tools
pause
exit /b 1

:BUILD_GCC
echo.
echo Building with G++ (Windows GDI)...
echo.

if not exist "bin" mkdir bin

g++ -std=c++14 -O2 -Wall -mwindows ^
    -I"include" -I"src/core" -I"src/ai" -I"src/graphics" ^
    src/main_windows.cpp ^
    src/core/HexGrid3D.cpp ^
    src/ai/AI3D.cpp ^
    src/ai/PathSearch3D.cpp ^
    src/graphics/Renderer3D_GDI.cpp ^
    -o bin/HexGame_3D.exe ^
    -lgdi32 -luser32

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo BUILD FAILED!
    pause
    exit /b 1
)

goto SUCCESS

:BUILD_MSVC
echo.
echo Building with MSVC (Windows GDI)...
echo.

if not exist "bin" mkdir bin

cl /EHsc /std:c++14 /O2 /W4 ^
    /I"include" /I"src/core" /I"src/ai" /I"src/graphics" ^
    src/main_windows.cpp ^
    src/core/HexGrid3D.cpp ^
    src/ai/AI3D.cpp ^
    src/ai/PathSearch3D.cpp ^
    src/graphics/Renderer3D_GDI.cpp ^
    /Fe:bin/HexGame_3D.exe ^
    /link user32.lib gdi32.lib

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
echo Executable: bin\HexGame_3D.exe
echo.
echo This is the 3D GRAPHICS version with:
echo   - 3D wireframe hexagonal grid visualization
echo   - Layer-by-layer view (press 0-6 or UP/DOWN)
echo   - Mouse click to place stones
echo   - Camera rotation (arrow keys)
echo   - Zoom (+/- keys)
echo   - AI opponent
echo.

set /p run="Run the 3D game now? (y/n): "
if /i "%run%"=="y" (
    echo.
    echo Starting 3D Hex Game...
    start bin\HexGame_3D.exe
)

pause
