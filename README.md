# ESP32 Sensor Monitor

This project monitors two sensors using an ESP32 microcontroller:
- **HX711 Load Cell Amplifier** for weight measurement
- **ADS1115 ADC** connected to a Bourns PTL30/TE SP2-50 String Potentiometer for position/speed measurement

## Hardware Setup

### Components
- ESP32 Development Board
- HX711 Load Cell Amplifier
- ADS1115 16-bit ADC
- SSD1306 128x64 OLED Display
- MicroSD Card Module
- Bourns PTL30/TE SP2-50 String Potentiometer
- 2x Tactile Buttons
- Load Cell (4-wire)

### Pin Connections

#### I2C Bus (shared SDA and SCL lines)
- **ADS1115:**
  - VDD → ESP32 3.3V
  - GND → ESP32 GND
  - SDA → ESP32 GPIO21 (I2C SDA)
  - SCL → ESP32 GPIO22 (I2C SCL)
  - ADDR → GND (default I2C address 0x48)

- **SSD1306 OLED:**
  - VCC → ESP32 3.3V
  - GND → ESP32 GND
  - SDA → ESP32 GPIO21 (I2C SDA)
  - SCL → ESP32 GPIO22 (I2C SCL)

#### HX711 (Load Cell Amplifier)
- VCC → ESP32 3.3V
- GND → ESP32 GND
- DT (Data) → ESP32 GPIO4
- SCK (Clock) → ESP32 GPIO5

#### Load Cell Wires
- Red → E+ (Excitation+)
- Black → E- (Excitation-)
- Green → A+ (Signal+)
- White → A- (Signal-)

#### MicroSD Card Module (SPI Interface)
- VCC → ESP32 3.3V
- GND → ESP32 GND
- CS → GPIO6
- MOSI → GPIO23
- MISO → GPIO19
- SCK → GPIO18

#### String Potentiometer
- One terminal → 3.3V
- Other terminal → GND
- Wiper → ADS1115 A0

#### Tactile Buttons
- Button 1 (Zero): One leg → GPIO13, Other leg → GND
- Button 2 (Valid): One leg → GPIO14, Other leg → GND
- Uses internal pull-up resistors

## Features

- **Real-time Display**: Shows current sensor values on OLED display
- **Data Logging**: Saves sensor data to SD card in CSV format
- **Calibration**: Zero button to calibrate load cell
- **Manual Logging**: Valid button to force data logging
- **Automatic Logging**: Data logged every 1 second

## Usage

1. **Power On**: System initializes and shows "System Ready!" on display
2. **Calibrate**: Press Zero button to zero the load cell
3. **Monitor**: View real-time sensor values on OLED display
4. **Log Data**: Data automatically logs to SD card every second
5. **Manual Log**: Press Valid button to force immediate data logging

## Data Format

Data is saved to `sensor_data.csv` on the SD card with the following format:
```
Timestamp,Load Cell (g),Potentiometer (V)
12345,125.50,2.456
12346,126.20,2.458
...
```

## Future Enhancements

- Bluetooth connectivity for tablet display
- Bluetooth data upload capability
- Multiple device synchronization
- Web-based configuration interface

## Libraries Used

- Adafruit ADS1X15 (ADS1115 support)
- Adafruit SSD1306 (OLED display)
- Adafruit GFX Library (Graphics)
- HX711 (Load cell amplifier)
- SD (SD card support)
- Adafruit BusIO (I2C/SPI support)

## Calibration

The load cell calibration factor is set to 1000.0 in the code. Adjust this value based on your specific load cell specifications for accurate weight measurements.

