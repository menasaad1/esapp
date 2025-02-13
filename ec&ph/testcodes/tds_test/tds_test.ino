#include <OneWire.h>
#include <DallasTemperature.h>

#define NUM_SENSORS 8
#define VREF 5
#define ADC_RESOLUTION 4096

// Define TDS and temperature sensor pins
uint8_t tdsPins[NUM_SENSORS] = {14,27,26,25,33,32,35,34}; 
uint8_t tempPins[NUM_SENSORS] = {2, 4, 5, 18, 19, 21, 22, 23};

// Create OneWire and DallasTemperature objects dynamically
OneWire* oneWires[NUM_SENSORS];
DallasTemperature* sensors[NUM_SENSORS];

// Arrays to store TDS and temperature values
float tdsValues[NUM_SENSORS] = {0};      // TDS readings
float temperatures[NUM_SENSORS] = {0};  // Temperature readings

// Timing variables
unsigned long previousMillis = 0;

#define TX_PIN 17  // Define TX pin for the transmitter ESP32
#define RX_PIN 16  // Define RX pin for the receiver ESP32

// Create a HardwareSerial object
HardwareSerial mySerial(1);  // Use UART1 for communication

void setup() {
  Serial.begin(9600);

  // Initialize all temperature sensors
  for (int i = 0; i < NUM_SENSORS; i++) {
    oneWires[i] = new OneWire(tempPins[i]);
    sensors[i] = new DallasTemperature(oneWires[i]);
    sensors[i]->begin();

    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(" on Pin ");
    Serial.print(tempPins[i]);
    Serial.println(" initialized.");
  }

  Serial.println("TDS and Temperature Sensors Test Start");
  mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART communication
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if it's time to read the sensors
  if (currentMillis - previousMillis >= 1000) {
    previousMillis = currentMillis;

    // Read temperature sensors
    for (int i = 0; i < NUM_SENSORS; i++) {
      sensors[i]->requestTemperatures();
      temperatures[i] = sensors[i]->getTempCByIndex(0);

      Serial.print("Sensor ");
      Serial.print(i + 1);
      Serial.print(" (Pin ");
      Serial.print(tempPins[i]);
      Serial.print("): ");

      if (temperatures[i] != DEVICE_DISCONNECTED_C) {
        Serial.print("TEMP");
        Serial.print(i);
        Serial.print(" = ");
        Serial.print(temperatures[i]);
        Serial.println(" °C");
      } else {
        Serial.println("Error: Sensor not responding!");
        temperatures[i] = -1.0;  // Mark as disconnected
      }
    }

    // Read TDS sensors
    for (int i = 0; i < NUM_SENSORS; i++) {
      int sensorValue = analogRead(tdsPins[i]);  // Read ADC value

      // Convert ADC reading to voltage
      float voltage = (sensorValue / float(ADC_RESOLUTION)) * VREF;

      // Convert voltage to TDS (Needs calibration)
      tdsValues[i] = voltage * 1000;  

      // Check if TDS sensor is connected
      Serial.print("tdsValues[");
      Serial.print(i);
      Serial.print("] = ");
      
      if (sensorValue < 0) {
        Serial.println("Sensor Not Connected!");
        tdsValues[i] = -1.0;
      } else {
        Serial.print(tdsValues[i], 2);
        Serial.println(" ppm");
      }
    }

    // Send data over UART
    for (int i = 0; i < NUM_SENSORS; i++) {
      mySerial.print("tdsValues[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(tdsValues[i], 2);
      mySerial.print(";temperatures[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(temperatures[i], 2);
      mySerial.println(";");
    }

    Serial.println("Data sent to receiver ESP.");
    Serial.println("====================================");
  }
}
