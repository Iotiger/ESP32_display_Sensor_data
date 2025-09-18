#include "DisplayManager.h"
#include "config.h"

DisplayManager::DisplayManager() : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET) {
}

bool DisplayManager::begin() {
    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        return false;
    }
    
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("ESP32 Sensor Monitor");
    display.println("Initializing...");
    display.display();
    
    return true;
}

void DisplayManager::updateDisplay(float loadCellValue, float potentiometerValue, bool isCalibrated, bool sdCardOk) {
    display.clearDisplay();
    display.setCursor(0, 0);
    
    display.println("=== Sensor Values ===");
    display.print("Load Cell: ");
    display.print(loadCellValue, 2);
    display.println(" g");
    
    display.print("Potentiometer: ");
    display.print(potentiometerValue, 3);
    display.println(" V");
    
    display.println("===================");
    display.print("Zeroed: ");
    display.println(isCalibrated ? "Yes" : "No");
    
    display.print("SD Card: ");
    display.println(sdCardOk ? "OK" : "Error");
    
    display.display();
}

void DisplayManager::showMessage(const String& message) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(message);
    display.display();
}

void DisplayManager::clearDisplay() {
    display.clearDisplay();
    display.display();
}

