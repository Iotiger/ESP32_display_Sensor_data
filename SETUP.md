# ESP32 Sensor Monitor - Setup Instructions

## Prerequisites

1. **PlatformIO IDE** or **PlatformIO CLI**
   - Download from: https://platformio.org/install
   - Or install PlatformIO extension in VS Code

2. **Hardware Components**
   - ESP32 Development Board
   - HX711 Load Cell Amplifier
   - ADS1115 16-bit ADC
   - SSD1306 128x64 OLED Display (I2C)
   - MicroSD Card Module
   - Bourns PTL30/TE SP2-50 String Potentiometer
   - 2x Tactile Buttons
   - Load Cell (4-wire)
   - Breadboard and jumper wires

## Hardware Connections

### Power Connections
- Connect ESP32 3.3V to breadboard power rail
- Connect ESP32 GND to breadboard ground rail
- Connect all component VCC/VDD pins to 3.3V rail
- Connect all component GND pins to ground rail

### I2C Bus (GPIO21 SDA, GPIO22 SCL)
- **ADS1115**: SDA→GPIO21, SCL→GPIO22, ADDR→GND
- **SSD1306 OLED**: SDA→GPIO21, SCL→GPIO22

### HX711 Load Cell
- DT→GPIO4, SCK→GPIO5
- Load Cell: Red→E+, Black→E-, Green→A+, White→A-

### MicroSD Card (SPI)
- CS→GPIO6, MOSI→GPIO23, MISO→GPIO19, SCK→GPIO18

### String Potentiometer
- One terminal→3.3V, Other terminal→GND, Wiper→ADS1115 A0

### Buttons
- Button 1 (Zero): One leg→GPIO13, Other leg→GND
- Button 2 (Valid): One leg→GPIO14, Other leg→GND

## Software Setup

### 1. Install PlatformIO
```bash
# Install PlatformIO CLI
pip install platformio

# Or install PlatformIO IDE from https://platformio.org/install
```

### 2. Clone/Download Project
```bash
# If using git
git clone <repository-url>
cd shane

# Or download and extract the project files
```

### 3. Build and Upload
```bash
# Build the project
pio run

# Upload to ESP32 (connect via USB)
pio run --target upload

# Monitor serial output
pio device monitor
```

### 4. Alternative: Use PlatformIO IDE
1. Open PlatformIO IDE
2. Open the project folder
3. Click "Build" button
4. Click "Upload" button
5. Click "Serial Monitor" button

## Calibration

### Load Cell Calibration
1. Power on the system
2. Wait for "System Ready!" message
3. Press Zero button to calibrate load cell
4. Place known weight on load cell to verify accuracy
5. Adjust `CALIBRATION_FACTOR` in `include/config.h` if needed

### Potentiometer Calibration
- The potentiometer voltage is automatically converted
- Range: 0V to 3.3V (0 to 32767 ADC value)
- No calibration needed for basic operation

## Usage

### Basic Operation
1. **Power On**: System initializes and shows "System Ready!"
2. **Calibrate**: Press Zero button to zero the load cell
3. **Monitor**: View real-time values on OLED display
4. **Log Data**: Data automatically saves to SD card every second
5. **Manual Log**: Press Valid button for immediate data logging

### Data Logging
- Data saved to `sensor_data.csv` on SD card
- Format: `Timestamp,Load Cell (g),Potentiometer (V)`
- Automatic logging every 1 second
- Manual logging via Valid button

### Display Information
- Load cell value in grams
- Potentiometer voltage
- Calibration status
- SD card status

## Troubleshooting

### Common Issues

1. **"ADS1115 Error!" on display**
   - Check I2C connections (SDA→GPIO21, SCL→GPIO22)
   - Verify ADS1115 power connections
   - Check I2C address (default 0x48)

2. **"SD Card Error!" on display**
   - Check SPI connections (CS→GPIO6, MOSI→GPIO23, MISO→GPIO19, SCK→GPIO18)
   - Verify SD card is inserted
   - Check SD card format (FAT32)

3. **Load cell readings unstable**
   - Check HX711 connections (DT→GPIO4, SCK→GPIO5)
   - Verify load cell wiring
   - Adjust calibration factor in code

4. **OLED display not working**
   - Check I2C connections
   - Verify OLED address (0x3C)
   - Check power connections

5. **Buttons not responding**
   - Check button connections
   - Verify pull-up resistors (internal pull-ups enabled in code)

### Serial Monitor Debug
- Open serial monitor at 115200 baud
- Check for initialization messages
- Monitor sensor readings
- Debug button presses

## Future Enhancements

- Bluetooth connectivity for tablet display
- Bluetooth data upload capability
- Multiple device synchronization
- Web-based configuration interface
- Data visualization dashboard

## Project Structure

```
shane/
├── platformio.ini          # PlatformIO configuration
├── src/
│   └── main.cpp            # Main program
├── include/
│   ├── config.h            # Pin definitions and settings
│   └── load_cell_config.h  # Load cell calibration factors
├── lib/
│   ├── SensorManager/      # Sensor management library
│   ├── DisplayManager/     # OLED display library
│   ├── DataLogger/         # SD card logging library
│   └── ButtonManager/      # Button handling library
├── examples/
│   └── sensor_test/        # Basic sensor test example
└── README.md               # Project documentation
```

## Support

For issues or questions:
1. Check the troubleshooting section
2. Verify hardware connections
3. Check serial monitor output
4. Review code comments and documentation
