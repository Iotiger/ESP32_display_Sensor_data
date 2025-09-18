#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <HX711.h>
#include <SD.h>
#include <SPI.h>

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

// Global objects
Adafruit_ADS1115 ads;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
HX711 scale;

// Variables
float loadCellValue = 0.0;
float potentiometerValue = 0.0;
float zeroOffset = 0.0;
bool isCalibrated = false;
unsigned long lastLogTime = 0;

// Button states
bool lastButtonZeroState = false;
bool lastButtonValidState = false;
unsigned long lastDebounceTime = 0;

// Function prototypes
void readSensors();
void checkButtons();
void updateDisplay();
void logDataToSD();
void forceLogData();
void createDataFile();

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Sensor Monitor Starting...");
  
  // Initialize I2C
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  
  // Initialize OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("ESP32 Sensor Monitor");
  display.println("Initializing...");
  display.display();
  delay(2000);
  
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
  scale.set_scale(CALIBRATION_FACTOR);
  scale.tare(); // Reset the scale to 0
  
  // Initialize SD card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD Card initialization failed!");
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("SD Card Error!");
    display.display();
  } else {
    Serial.println("SD Card initialized successfully");
  }
  
  // Initialize buttons with internal pull-up
  pinMode(BUTTON_ZERO_PIN, INPUT_PULLUP);
  pinMode(BUTTON_VALID_PIN, INPUT_PULLUP);
  
  // Create data file header
  createDataFile();
  
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("System Ready!");
  display.println("Press Zero to calibrate");
  display.println("Press Valid to log data");
  display.display();
  
  Serial.println("System initialized successfully");
}

void loop() {
  // Read sensor values
  readSensors();
  
  // Check button presses
  checkButtons();
  
  // Update display
  updateDisplay();
  
  // Log data to SD card
  logDataToSD();
  
  delay(100); // Small delay for stability
}

void readSensors() {
  // Read load cell value
  if (scale.is_ready()) {
    loadCellValue = scale.get_units(5); // Average of 5 readings
  }
  
  // Read potentiometer value from ADS1115
  int16_t adcValue = ads.readADC_SingleEnded(0);
  potentiometerValue = (adcValue * 3.3) / 32767.0; // Convert to voltage
}

void checkButtons() {
  // Read button states
  bool currentButtonZeroState = !digitalRead(BUTTON_ZERO_PIN); // Inverted because of pull-up
  bool currentButtonValidState = !digitalRead(BUTTON_VALID_PIN);
  
  // Check for button press (rising edge) with debouncing
  if (currentButtonZeroState != lastButtonZeroState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > BUTTON_DEBOUNCE_MS) {
    if (currentButtonZeroState && !lastButtonZeroState) {
      zeroOffset = loadCellValue;
      isCalibrated = true;
      Serial.println("Load cell zeroed");
    }
  }
  
  if (currentButtonValidState != lastButtonValidState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > BUTTON_DEBOUNCE_MS) {
    if (currentButtonValidState && !lastButtonValidState) {
      // Force immediate data logging
      forceLogData();
      Serial.println("Data logged manually");
    }
  }
  
  // Update previous states
  lastButtonZeroState = currentButtonZeroState;
  lastButtonValidState = currentButtonValidState;
}

void updateDisplay() {
  display.clearDisplay();
  display.setCursor(0, 0);
  
  display.println("=== Sensor Values ===");
  display.print("Load Cell: ");
  display.print(loadCellValue - zeroOffset, 2);
  display.println(" g");
  
  display.print("Potentiometer: ");
  display.print(potentiometerValue, 3);
  display.println(" V");
  
  display.println("===================");
  display.print("Zeroed: ");
  display.println(isCalibrated ? "Yes" : "No");
  
  display.print("SD Card: ");
  display.println(SD.cardType() != CARD_NONE ? "OK" : "Error");
  
  display.display();
}

void logDataToSD() {
  // Log data every logInterval milliseconds
  if (millis() - lastLogTime >= LOG_INTERVAL_MS) {
    forceLogData();
  }
}

void forceLogData() {
  if (SD.cardType() != CARD_NONE) {
    File dataFile = SD.open(DATA_FILENAME, FILE_WRITE);
    if (dataFile) {
      dataFile.print(millis());
      dataFile.print(",");
      dataFile.print(loadCellValue - zeroOffset, 2);
      dataFile.print(",");
      dataFile.println(potentiometerValue, 3);
      dataFile.close();
      
      lastLogTime = millis();
      Serial.println("Data logged to SD card");
    } else {
      Serial.println("Error opening data file");
    }
  }
}

void createDataFile() {
  if (SD.cardType() != CARD_NONE) {
    File dataFile = SD.open(DATA_FILENAME, FILE_WRITE);
    if (dataFile) {
      dataFile.println("Timestamp,Load Cell (g),Potentiometer (V)");
      dataFile.close();
      Serial.println("Data file created with header");
    }
  }
}

