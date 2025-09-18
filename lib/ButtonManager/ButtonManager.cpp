#include "ButtonManager.h"
#include "config.h"

ButtonManager::ButtonManager(int zeroPin, int validPin) 
    : zeroButtonPin(zeroPin), validButtonPin(validPin), 
      lastZeroButtonState(false), lastValidButtonState(false),
      lastDebounceTime(0), debounceDelay(BUTTON_DEBOUNCE_MS) {
}

void ButtonManager::begin() {
    pinMode(zeroButtonPin, INPUT_PULLUP);
    pinMode(validButtonPin, INPUT_PULLUP);
}

bool ButtonManager::checkZeroButton() {
    bool currentState = !digitalRead(zeroButtonPin); // Inverted because of pull-up
    
    if (currentState != lastZeroButtonState) {
        lastDebounceTime = millis();
    }
    
    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentState && !lastZeroButtonState) {
            lastZeroButtonState = currentState;
            return true;
        }
    }
    
    lastZeroButtonState = currentState;
    return false;
}

bool ButtonManager::checkValidButton() {
    bool currentState = !digitalRead(validButtonPin); // Inverted because of pull-up
    
    if (currentState != lastValidButtonState) {
        lastDebounceTime = millis();
    }
    
    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentState && !lastValidButtonState) {
            lastValidButtonState = currentState;
            return true;
        }
    }
    
    lastValidButtonState = currentState;
    return false;
}

void ButtonManager::update() {
    checkZeroButton();
    checkValidButton();
}

