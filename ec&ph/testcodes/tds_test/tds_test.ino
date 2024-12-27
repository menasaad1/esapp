#include "tdsclass.h"
#define NUM_SENSORS 8
#define VREF 3.3
#define ADC_RESOLUTION 4096
#define READ_INTERVAL 2000 // Interval between sensor readings in milliseconds

// Define TDS and temperature sensor pins
uint8_t tdsPins[NUM_SENSORS] = {34, 35, 32, 33, 25, 26, 27, 14};
uint8_t tempPins[NUM_SENSORS] = {4, 5, 15, 13, 12, 14, 2, 0};

// Arrays to store results
float tdsValues[NUM_SENSORS];
float temperatures[NUM_SENSORS];

// Create a TDSReader object
TDSReader tdsReader(VREF, ADC_RESOLUTION);

// Timing variables
unsigned long previousMillis = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("TDS and Temperature Sensors Test Start");
}

void loop() {
    // Get the current time
    unsigned long currentMillis = millis();

    // Check if it's time to read the sensors
    if (currentMillis - previousMillis >= READ_INTERVAL) {
        // Update the previousMillis to the current time
        previousMillis = currentMillis;

        // Read all 8 sensors
        for (int i = 0; i < NUM_SENSORS; i++) {
            tdsReader.readSensors(tdsPins[i], tempPins[i], tdsValues[i], temperatures[i]);

            // Print results for each sensor
            Serial.print("Sensor ");
            Serial.print(i + 1);
            Serial.print(" - Temperature: ");
            Serial.print(temperatures[i], 2);
            Serial.print(" °C, TDS: ");
            Serial.print(tdsValues[i], 2);
            Serial.println(" ppm");
        }

        Serial.println("====================================");
    }

    // Perform other tasks here without blocking
    // e.g., handle other sensors, communication, etc.
}
