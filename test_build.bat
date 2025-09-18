@echo off
echo Testing ESP32 Sensor Monitor Project...
echo.

REM Check if PlatformIO is installed
where pio >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo PlatformIO CLI not found.
    echo.
    echo Please install PlatformIO:
    echo 1. Download from: https://platformio.org/install/cli
    echo 2. Or install PlatformIO extension in VS Code
    echo 3. Or use Arduino IDE with ESP32 board package
    echo.
    echo Alternative: Use Arduino IDE
    echo 1. Install ESP32 board package
    echo 2. Copy src/main.cpp content to Arduino IDE
    echo 3. Install required libraries manually
    echo.
    pause
    exit /b 1
)

echo PlatformIO found. Building project...
pio run

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
    echo.
    echo To upload to ESP32:
    echo   pio run --target upload
    echo.
    echo To monitor serial output:
    echo   pio device monitor
) else (
    echo.
    echo Build failed! Check the error messages above.
    echo.
    echo Common solutions:
    echo 1. Make sure all libraries are installed
    echo 2. Check that ESP32 board is connected
    echo 3. Verify all files are in correct locations
)

pause

