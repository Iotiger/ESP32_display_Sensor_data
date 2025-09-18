#ifndef BUTTONMANAGER_H
#define BUTTONMANAGER_H

#include <Arduino.h>

class ButtonManager {
private:
    int zeroButtonPin;
    int validButtonPin;
    bool lastZeroButtonState;
    bool lastValidButtonState;
    unsigned long lastDebounceTime;
    unsigned long debounceDelay;
    
public:
    ButtonManager(int zeroPin, int validPin);
    void begin();
    bool checkZeroButton();
    bool checkValidButton();
    void update();
};

#endif // BUTTONMANAGER_H

