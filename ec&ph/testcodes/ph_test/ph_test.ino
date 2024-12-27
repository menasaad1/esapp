#include "DFRobot_ESP_PH.h"
#include "EEPROM.h"

#define ESPADC 4096.0   // ESP ADC Resolution
#define ESPVOLTAGE 3300 // ESP Voltage in mV

// Define GPIO pins for 8 sensors
#define NUM_SENSORS 8
const int PH_PINS[NUM_SENSORS] = {  35,32, 33, 25, 26,27,14,12};

DFRobot_ESP_PH ph[NUM_SENSORS]; // Create an instance for each sensor
float voltage[NUM_SENSORS];     // Store voltages
float phValue[NUM_SENSORS];     // Store pH values
float temperature[NUM_SENSORS]; // Store temperatures (optional)

// Temperature initialization (if all sensors use the same temperature sensor, you only need one)
float defaultTemperature = 25.0; // Default temperature for compensation

void setup()
{
    Serial.begin(115200);
    EEPROM.begin(32 * NUM_SENSORS); // Increase EEPROM size for multiple sensors
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        ph[i].begin(); // Initialize each sensor
        temperature[i] = defaultTemperature; // Set default temperature
    }
}

void loop()
{
    static unsigned long timepoint = millis();
    if (millis() - timepoint > 1000U) // Read sensors every second
    {
        timepoint = millis();
        readAllSensors();
        printAllSensors();
    }

    // Calibration can still be done per sensor, using appropriate logic or serial commands
}

void readAllSensors()
{
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        // Read the voltage for the current sensor
        voltage[i] = analogRead(PH_PINS[i]) / ESPADC * ESPVOLTAGE;

        // Optionally, update temperature for the sensor if you have multiple temperature sensors
        // temperature[i] = readTemperature(i);

        // Calculate pH value with temperature compensation
        phValue[i] = ph[i].readPH(voltage[i], temperature[i]);
    }
}

void printAllSensors()
{
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        Serial.print("Sensor ");
        Serial.print(i + 1);
        Serial.print(" - Voltage: ");
        Serial.print(voltage[i], 4);
        Serial.print(" mV, Temperature: ");
        Serial.print(temperature[i], 1);
        Serial.print(" °C, pH: ");
        if (phValue[i]>0) {
         Serial.println(phValue[i], 4);
        }else{
             Serial.println("__");
        }
       
    }
}

