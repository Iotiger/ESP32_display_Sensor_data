#ifndef CONFIG_H
#define CONFIG_H

// Pin definitions
#define HX711_DT_PIN 4
#define HX711_SCK_PIN 5
#define SD_CS_PIN 6
#define BUTTON_ZERO_PIN 13
#define BUTTON_VALID_PIN 14

// I2C pins
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

// OLED display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// ADS1115 settings
#define ADS1115_ADDRESS 0x48

// HX711 calibration factor (adjust based on your load cell)
#define CALIBRATION_FACTOR 1000.0

// Data logging settings
#define LOG_INTERVAL_MS 1000  // Log every 1 second
#define DATA_FILENAME "sensor_data.csv"

// Button debounce settings
#define BUTTON_DEBOUNCE_MS 50

#endif // CONFIG_H
