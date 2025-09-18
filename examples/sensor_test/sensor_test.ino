/*
 * ESP32 Sensor Test
 * This example demonstrates basic functionality of each sensor component
 * Use this to verify your hardware connections before running the main program
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_SSD1306.h>
#include <HX711.h>

// Pin definitions
#define HX711_DT_PIN 4
#define HX711_SCK_PIN 5
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// ADS1115 settings
#define ADS1115_ADDRESS 0x48

// Objects
Adafruit_ADS1115 ads;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
HX711 scale;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Sensor Test Starting...");
  
  // Initialize I2C
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  
  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 allocation failed");
    for(;;);
  }
  
  // Initialize ADS1115
  if (!ads.begin(ADS1115_ADDRESS)) {
    Serial.println("Failed to initialize ADS1115");
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("ADS1115 Error!");
    display.display();
    while (1);
  }
  
  // Initialize HX711
  scale.begin(HX711_DT_PIN, HX711_SCK_PIN);
  scale.set_scale(1000.0); // Adjust based on your load cell
  scale.tare();
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Sensor Test Ready");
  display.println("Check Serial Monitor");
  display.display();
  
  Serial.println("All sensors initialized successfully");
  Serial.println("Reading sensor values...");
}

void loop() {
  // Read load cell
  if (scale.is_ready()) {
    float loadCellValue = scale.get_units(5);
    Serial.print("Load Cell: ");
    Serial.print(loadCellValue, 2);
    Serial.println(" g");
  }
  
  // Read potentiometer
  int16_t adcValue = ads.readADC_SingleEnded(0);
  float voltage = (adcValue * 3.3) / 32767.0;
  Serial.print("Potentiometer: ");
  Serial.print(voltage, 3);
  Serial.println(" V");
  
  // Update display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("=== Sensor Test ===");
  display.print("Load Cell: ");
  display.print(scale.is_ready() ? scale.get_units(1) : 0, 1);
  display.println(" g");
  display.print("Pot Voltage: ");
  display.print(voltage, 2);
  display.println(" V");
  display.display();
  
  delay(1000);
}
