#!/bin/bash

echo "Building ESP32 Sensor Monitor Project..."
echo

# Check if PlatformIO is installed
if ! command -v pio &> /dev/null; then
    echo "PlatformIO CLI not found. Please install PlatformIO."
    echo "Download from: https://platformio.org/install/cli"
    exit 1
fi

echo "Compiling project..."
pio run

if [ $? -eq 0 ]; then
    echo
    echo "Build successful!"
    echo
    echo "To upload to ESP32:"
    echo "  pio run --target upload"
    echo
    echo "To monitor serial output:"
    echo "  pio device monitor"
else
    echo
    echo "Build failed! Check the error messages above."
    exit 1
fi

