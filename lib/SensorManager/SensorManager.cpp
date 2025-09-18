#include "SensorManager.h"
#include "config.h"

SensorManager::SensorManager() : zeroOffset(0.0), isCalibrated(false) {
}

bool SensorManager::begin() {
    // Initialize HX711
    scale.begin(HX711_DT_PIN, HX711_SCK_PIN);
    scale.set_scale(CALIBRATION_FACTOR);
    scale.tare(); // Reset the scale to 0
    
    // Initialize ADS1115
    if (!ads.begin(ADS1115_ADDRESS)) {
        return false;
    }
    
    return true;
}

void SensorManager::readSensors(float& loadCellValue, float& potentiometerValue) {
    // Read load cell value
    if (scale.is_ready()) {
        loadCellValue = scale.get_units(5); // Average of 5 readings
    }
    
    // Read potentiometer value from ADS1115
    int16_t adcValue = ads.readADC_SingleEnded(0);
    potentiometerValue = (adcValue * 3.3) / 32767.0; // Convert to voltage
}

void SensorManager::zeroLoadCell() {
    zeroOffset = 0.0; // Will be set when reading current value
    isCalibrated = true;
}

bool SensorManager::isLoadCellCalibrated() const {
    return isCalibrated;
}

void SensorManager::setCalibrationFactor(float factor) {
    scale.set_scale(factor);
}

