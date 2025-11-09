# EASY SETUP - Auto-downloads everything!
# Run this script and it will set up everything for you

Write-Host "================================================" -ForegroundColor Cyan
Write-Host "  TRUE 3D HEX GAME - Automated Setup" -ForegroundColor Cyan
Write-Host "================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "This script will:" -ForegroundColor Yellow
Write-Host "  1. Install Chocolatey (package manager)" -ForegroundColor White
Write-Host "  2. Install MinGW (C++ compiler)" -ForegroundColor White
Write-Host "  3. Install CMake (build tool)" -ForegroundColor White
Write-Host "  4. Download GLFW automatically" -ForegroundColor White
Write-Host "  5. Download GLAD automatically" -ForegroundColor White
Write-Host ""

$continue = Read-Host "Continue? (y/n)"
if ($continue -ne 'y') {
    exit 0
}

Write-Host ""
Write-Host "Starting setup..." -ForegroundColor Green
Write-Host ""

# Install Chocolatey
Write-Host "[1/5] Installing Chocolatey..." -ForegroundColor Yellow
try {
    if (!(Get-Command choco -ErrorAction SilentlyContinue)) {
        Set-ExecutionPolicy Bypass -Scope Process -Force
        [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
        Invoke-Expression ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
        Write-Host "✓ Chocolatey installed!" -ForegroundColor Green
    } else {
        Write-Host "✓ Chocolatey already installed!" -ForegroundColor Green
    }
} catch {
    Write-Host "✗ Failed to install Chocolatey: $_" -ForegroundColor Red
    exit 1
}

# Refresh PATH
$env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")

# Install MinGW
Write-Host ""
Write-Host "[2/5] Installing MinGW (C++ compiler)..." -ForegroundColor Yellow
try {
    choco install mingw -y --force --limit-output
    Write-Host "✓ MinGW installed!" -ForegroundColor Green
} catch {
    Write-Host "✗ Failed to install MinGW: $_" -ForegroundColor Red
}

# Install CMake  
Write-Host ""
Write-Host "[3/5] Installing CMake..." -ForegroundColor Yellow
try {
    choco install cmake -y --force --limit-output
    Write-Host "✓ CMake installed!" -ForegroundColor Green
} catch {
    Write-Host "✗ Failed to install CMake: $_" -ForegroundColor Red
}

# Refresh PATH again
$env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")

# Download GLFW
Write-Host ""
Write-Host "[4/5] Downloading GLFW..." -ForegroundColor Yellow
try {
    $glfwUrl = "https://github.com/glfw/glfw/releases/download/3.3.8/glfw-3.3.8.bin.WIN64.zip"
    Invoke-WebRequest -Uri $glfwUrl -OutFile "glfw.zip" -UseBasicParsing
    Expand-Archive -Path "glfw.zip" -DestinationPath "temp_glfw" -Force
    
    New-Item -ItemType Directory -Force -Path "external\glfw\include" | Out-Null
    New-Item -ItemType Directory -Force -Path "external\glfw\lib" | Out-Null
    
    Copy-Item -Path "temp_glfw\glfw-3.3.8.bin.WIN64\include\GLFW" -Destination "external\glfw\include\" -Recurse -Force
    Copy-Item -Path "temp_glfw\glfw-3.3.8.bin.WIN64\lib-mingw-w64\libglfw3.a" -Destination "external\glfw\lib\" -Force
    
    Remove-Item "glfw.zip" -Force
    Remove-Item "temp_glfw" -Recurse -Force
    
    Write-Host "✓ GLFW downloaded and installed!" -ForegroundColor Green
} catch {
    Write-Host "✗ Failed to download GLFW: $_" -ForegroundColor Red
}

# Download GLAD (using a pre-generated version)
Write-Host ""
Write-Host "[5/5] Setting up GLAD..." -ForegroundColor Yellow
Write-Host "Opening GLAD generator in browser..." -ForegroundColor Cyan
Write-Host "Please configure: GL 3.3, Core, Generate a loader" -ForegroundColor White
Start-Process "https://glad.dav1d.de/"

Write-Host ""
Write-Host "After downloading GLAD zip:" -ForegroundColor Yellow
Write-Host "  1. Extract the zip file" -ForegroundColor White
Write-Host "  2. Copy files:" -ForegroundColor White
Write-Host "     - src/glad.c  →  external/glad/src/glad.c" -ForegroundColor White
Write-Host "     - include/glad/  →  external/glad/include/glad/" -ForegroundColor White
Write-Host "     - include/KHR/  →  external/glad/include/KHR/" -ForegroundColor White
Write-Host ""

Read-Host "Press Enter after copying GLAD files"

Write-Host ""
Write-Host "================================================" -ForegroundColor Green
Write-Host "  SETUP COMPLETE!" -ForegroundColor Green
Write-Host "================================================" -ForegroundColor Green
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "  1. Close this PowerShell window" -ForegroundColor White
Write-Host "  2. Open a NEW PowerShell window" -ForegroundColor White
Write-Host "  3. Run: cd True3DHexGame" -ForegroundColor White
Write-Host "  4. Run: .\build-easy.ps1" -ForegroundColor White
Write-Host ""

Read-Host "Press Enter to finish"
