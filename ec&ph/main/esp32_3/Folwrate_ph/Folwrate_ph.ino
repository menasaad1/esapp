#define TX_PIN 17  // Define TX pin for the transmitter ESP32
#define RX_PIN 16  // Define RX pin for the receiver ESP32
HardwareSerial mySerial(1);  // Use UART1 for communication

// PH
#include "DFRobot_ESP_PH.h" // download this library by youtube
#define ESPADC 4096.0   // ESP ADC Resolution
#define ESPVOLTAGE 3300 // ESP Voltage in mV

// Define GPIO pins for 8 sensors
#define NUM_SENSORS 8
const int PH_PINS[NUM_SENSORS] = {35, 34, 33, 32, 39, 36, 25, 26};

DFRobot_ESP_PH ph[NUM_SENSORS]; // Create an instance for each sensor
float voltage[NUM_SENSORS];     // Store voltages
float phValue[NUM_SENSORS];     // Store pH values
float temperatures[NUM_SENSORS]; // Store temperatures (optional)

// Temperature initialization (if all sensors use the same temperature sensor, you only need one)
float defaultTemperature = 25.0; // Default temperature for compensation
unsigned long oldtimesenddata = 0;
//flowRates

#define NUM_SENSORS 8 // Number of sensors

// Arrays to store data for each sensor
volatile int pulseCounts[NUM_SENSORS] = {0};     // Pulse counts for each sensor
float flowRates[NUM_SENSORS] = {0};              // Flow rates in mL/s
unsigned long totalMilliLitres[NUM_SENSORS] = {0}; // Total volume in mL
unsigned long oldTimeflowrate = 0;                       // Timer for processing data

// Sensor pins (adjust pins based on your setup)
const int sensorPins[NUM_SENSORS] = {15 , 2, 4, 27, 14, 5, 18, 19}; // Digital pins for the 8 sensors

// Forward declarations for ISRs
void pulseCounter0();
void pulseCounter1();
void pulseCounter2();
void pulseCounter3();
void pulseCounter4();
void pulseCounter5();
void pulseCounter6();
void pulseCounter7();

// Array of ISR function pointers
void (*pulseCounterISRs[NUM_SENSORS])() = {
    pulseCounter0, pulseCounter1, pulseCounter2, pulseCounter3,
    pulseCounter4, pulseCounter5, pulseCounter6, pulseCounter7
    };

void setup() {
   Serial.begin(9600);
   mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART communication
   // Initialize each sensor's pin and attach its ISR
  for (int i = 0; i < NUM_SENSORS; i++) {
    ph[i].begin(); // Initialize each sensor
    temperatures[i] = 0; // Set default temperature
    pinMode(sensorPins[i], INPUT_PULLUP); // Set each sensor pin as input with pull-up
    attachInterrupt(digitalPinToInterrupt(sensorPins[i]), pulseCounterISRs[i], FALLING);
  }
}
  void loop() {
 pH();
 FlowRates();
 sendto_esp1();
 get_temp_esp1();
}

void sendto_esp1(){
  // connect esp32_1
 // Get the current time
  unsigned long currentMillis = millis();

  // Check if it's time to read the sensors
  if (currentMillis - oldtimesenddata >= 1000) {
    // Update the previousMillis to the current time
    oldtimesenddata = currentMillis;

 for (int i = 0; i < NUM_SENSORS; i++) {
      // Transmit data using the same variable names
      mySerial.print("phValue[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(phValue[i], 2);
      mySerial.print(";flowRates[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(flowRates[i], 2);
      mySerial.println(";");
      mySerial.print(";totalMilliLitres[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(totalMilliLitres[i], 2);
      mySerial.println(";");
    }

    Serial.println("Data sent to receiver ESP1.");
    Serial.println("====================================");
  }
}
void get_temp_esp1(){
while (mySerial.available()) {
    String incomingData = mySerial.readStringUntil('\n'); 
   
     // Read incoming data line by line
    parseData(incomingData);  // Parse the received data
  }

}

void parseData(String data) {
    int startIndex = 0;

    while ((startIndex = data.indexOf("temperatures[", startIndex)) != -1) {
        // Extract the sensor index
        int sensorIndexStart = startIndex + 13; // Length of "temperatures["
        int sensorIndexEnd = data.indexOf("]", sensorIndexStart);
        int sensorIndex = data.substring(sensorIndexStart, sensorIndexEnd).toInt();

        // Extract the temperature value
        int valueStart = data.indexOf("=", sensorIndexEnd) + 1;
        int valueEnd = data.indexOf(";", valueStart);
        float temperatureValue = data.substring(valueStart, valueEnd).toFloat();

        // Validate and store the temperature
        if (sensorIndex >= 0 && sensorIndex < NUM_SENSORS) {
            temperatures[sensorIndex] = temperatureValue;
        }

        // Move to the next segment
        startIndex = valueEnd + 1;
    }
}

