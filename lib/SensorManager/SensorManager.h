#ifndef SENSORMANAGER_H
#define SENSORMANAGER_H

#include <Arduino.h>
#include <Adafruit_ADS1X15.h>
#include <HX711.h>

class SensorManager {
private:
    HX711 scale;
    Adafruit_ADS1115 ads;
    float zeroOffset;
    bool isCalibrated;
    
public:
    SensorManager();
    bool begin();
    void readSensors(float& loadCellValue, float& potentiometerValue);
    void zeroLoadCell();
    bool isLoadCellCalibrated() const;
    void setCalibrationFactor(float factor);
};

#endif // SENSORMANAGER_H

