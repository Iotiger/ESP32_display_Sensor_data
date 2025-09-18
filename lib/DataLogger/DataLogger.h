#ifndef DATALOGGER_H
#define DATALOGGER_H

#include <Arduino.h>
#include <SD.h>

class DataLogger {
private:
    int csPin;
    unsigned long lastLogTime;
    unsigned long logInterval;
    String filename;
    
public:
    DataLogger(int csPin, unsigned long logInterval, const String& filename);
    bool begin();
    void logData(float loadCellValue, float potentiometerValue);
    void forceLogData(float loadCellValue, float potentiometerValue);
    bool isSDCardOk();
    void createDataFile();
};

#endif // DATALOGGER_H

