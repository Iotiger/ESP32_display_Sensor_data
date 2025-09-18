#ifndef LOAD_CELL_CONFIG_H
#define LOAD_CELL_CONFIG_H

// Load Cell Calibration Factors
// Adjust these values based on your specific load cell

// Common load cell calibration factors (grams per unit)
#define LOAD_CELL_1KG_FACTOR 1000.0      // 1kg load cell
#define LOAD_CELL_5KG_FACTOR 5000.0      // 5kg load cell
#define LOAD_CELL_10KG_FACTOR 10000.0    // 10kg load cell
#define LOAD_CELL_20KG_FACTOR 20000.0    // 20kg load cell

// Default calibration factor (change this to match your load cell)
#define DEFAULT_CALIBRATION_FACTOR LOAD_CELL_1KG_FACTOR

// Load cell sensitivity settings
#define LOAD_CELL_SAMPLES 5              // Number of samples to average
#define LOAD_CELL_TIMEOUT 1000           // Timeout in milliseconds

// Load cell tare settings
#define LOAD_CELL_TARE_SAMPLES 10        // Number of samples for tare
#define LOAD_CELL_TARE_TIMEOUT 2000      // Tare timeout in milliseconds

#endif // LOAD_CELL_CONFIG_H

