@echo off
echo Building ESP32 Sensor Monitor Project...
echo.

REM Check if PlatformIO is installed
where pio >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo PlatformIO CLI not found. Please install PlatformIO.
    echo Download from: https://platformio.org/install/cli
    pause
    exit /b 1
)

echo Compiling project...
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
)

pause

