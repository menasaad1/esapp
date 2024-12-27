#include "tdsclass.h"

#define NUM_SENSORS 8
#define VREF 5
#define ADC_RESOLUTION 4096
#define READ_INTERVAL 2000  // Interval between sensor readings in milliseconds

// Define TDS and temperature sensor pins
uint8_t tdsPins[NUM_SENSORS] = { 34, 35, 32, 33, 25, 26, 27, 12 };
uint8_t tempPins[NUM_SENSORS] = { 4, 5, 15, 13, 14, 2, 22, 23 };

// Arrays to store TDS and temperature values
float tdsValues[NUM_SENSORS] = {0};      // TDS readings
float temperatures[NUM_SENSORS] = {0};  // Temperature readings

// Create a TDSReader object
TDSReader tdsReader(VREF, ADC_RESOLUTION);

// Timing variables
unsigned long previousMillis = 0;

#define TX_PIN 17  // Define TX pin for the transmitter ESP32
#define RX_PIN 16  // Define RX pin for the receiver ESP32

// Create a HardwareSerial object
HardwareSerial mySerial(1);  // Use UART1 for communication

void setup() {
  Serial.begin(9600);
  Serial.println("TDS and Temperature Sensors Test Start");
  mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART communication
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
        
      //  if(tdsValues[i]<=0){
      //     tdsValues[i]=-1.0;
      //   }

      // Transmit data using the same variable names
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
