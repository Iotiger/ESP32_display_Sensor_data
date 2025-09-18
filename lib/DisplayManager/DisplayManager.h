#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>

class DisplayManager {
private:
    Adafruit_SSD1306 display;
    
public:
    DisplayManager();
    bool begin();
    void updateDisplay(float loadCellValue, float potentiometerValue, bool isCalibrated, bool sdCardOk);
    void showMessage(const String& message);
    void clearDisplay();
};

#endif // DISPLAYMANAGER_H

