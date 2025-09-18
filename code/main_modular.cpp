#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "SensorManager.h"
#include "DisplayManager.h"
#include "DataLogger.h"
#include "ButtonManager.h"

// Global objects
SensorManager sensorManager;
DisplayManager displayManager;
DataLogger dataLogger(SD_CS_PIN, LOG_INTERVAL_MS, DATA_FILENAME);
ButtonManager buttonManager(BUTTON_ZERO_PIN, BUTTON_VALID_PIN);

// Variables
float loadCellValue = 0.0;
float potentiometerValue = 0.0;
float zeroOffset = 0.0;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Sensor Monitor Starting...");
  
  // Initialize I2C
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  
  // Initialize display
  if (!displayManager.begin()) {
    Serial.println("Display initialization failed");
    while(1);
  }
  delay(2000);
  
  // Initialize sensors
  if (!sensorManager.begin()) {
    Serial.println("Sensor initialization failed");
    displayManager.showMessage("Sensor Error!");
    while(1);
  }
  
  // Initialize SD card
  if (!dataLogger.begin()) {
    Serial.println("SD Card initialization failed!");
    displayManager.showMessage("SD Card Error!");
  } else {
    Serial.println("SD Card initialized successfully");
  }
  
  // Initialize buttons
  buttonManager.begin();
  
  displayManager.showMessage("System Ready!\nPress Zero to calibrate\nPress Valid to log data");
  
  Serial.println("System initialized successfully");
}

void loop() {
  // Read sensor values
  sensorManager.readSensors(loadCellValue, potentiometerValue);
  
  // Check button presses
  if (buttonManager.checkZeroButton()) {
    zeroOffset = loadCellValue;
    sensorManager.zeroLoadCell();
    Serial.println("Load cell zeroed");
  }
  
  if (buttonManager.checkValidButton()) {
    dataLogger.forceLogData(loadCellValue - zeroOffset, potentiometerValue);
    Serial.println("Data logged manually");
  }
  
  // Update display
  displayManager.updateDisplay(loadCellValue - zeroOffset, potentiometerValue, 
                              sensorManager.isLoadCellCalibrated(), dataLogger.isSDCardOk());
  
  // Log data to SD card
  dataLogger.logData(loadCellValue - zeroOffset, potentiometerValue);
  
  delay(100); // Small delay for stability
}

