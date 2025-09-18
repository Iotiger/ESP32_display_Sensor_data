#include "DataLogger.h"
#include "config.h"

DataLogger::DataLogger(int csPin, unsigned long logInterval, const String& filename) 
    : csPin(csPin), lastLogTime(0), logInterval(logInterval), filename(filename) {
}

bool DataLogger::begin() {
    if (!SD.begin(csPin)) {
        return false;
    }
    
    createDataFile();
    return true;
}

void DataLogger::logData(float loadCellValue, float potentiometerValue) {
    // Log data every logInterval milliseconds
    if (millis() - lastLogTime >= logInterval) {
        forceLogData(loadCellValue, potentiometerValue);
    }
}

void DataLogger::forceLogData(float loadCellValue, float potentiometerValue) {
    if (SD.cardType() != CARD_NONE) {
        File dataFile = SD.open(filename.c_str(), FILE_WRITE);
        if (dataFile) {
            dataFile.print(millis());
            dataFile.print(",");
            dataFile.print(loadCellValue, 2);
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

bool DataLogger::isSDCardOk() {
    return SD.cardType() != CARD_NONE;
}

void DataLogger::createDataFile() {
    if (SD.cardType() != CARD_NONE) {
        File dataFile = SD.open(filename.c_str(), FILE_WRITE);
        if (dataFile) {
            dataFile.println("Timestamp,Load Cell (g),Potentiometer (V)");
            dataFile.close();
            Serial.println("Data file created with header");
        }
    }
}

