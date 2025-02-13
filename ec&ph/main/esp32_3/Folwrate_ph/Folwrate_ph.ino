#include <EEPROM.h>

#define TX_PIN 17  // Define TX pin for the transmitter ESP32
#define RX_PIN 16  // Define RX pin for the receiver ESP32
HardwareSerial mySerial(1);  // Use UART1 for communication

// PH
#include "DFRobot_ESP_PH.h" // download this library by youtube
#define ESPADC 4096.0   // ESP ADC Resolution
#define ESPVOLTAGE 3300 // ESP Voltage in mV

// Define GPIO pins for 8 sensors
#define NUM_SENSORS 8
const int PH_PINS[NUM_SENSORS] = {34, 35, 32, 33, 25, 26, 27, 14};

DFRobot_ESP_PH ph[NUM_SENSORS]; // Create an instance for each sensor
float voltage[NUM_SENSORS];     // Store voltages
float phValue[NUM_SENSORS];     // Store pH values
float temperatures[NUM_SENSORS]; // Store temperatures (optional)

// Temperature initialization (if all sensors use the same temperature sensor, you only need one)
float defaultTemperature = 25.0; // Default temperature for compensation
unsigned long oldtimesenddata = 0;
//flowRates

#define rest_input_auto  12   
#define rest_input_manul  13   
#define NUM_SENSORS_flow 10 // Number of sensors

// Arrays to store data for each sensor
volatile int pulseCounts[NUM_SENSORS_flow] = {0};     // Pulse counts for each sensor
float flowRates[NUM_SENSORS_flow] = {0};              // Flow rates in mL/s
unsigned long totalMilliLitres[NUM_SENSORS_flow] = {0}; // Total volume in mL
unsigned long oldTimeflowrate = 0;                       // Timer for processing data
bool reset_daily_solenoid = false;
 bool check_reset_daily_solenoid = false;
// Sensor pins (adjust pins based on your setup)
const int sensorPins[NUM_SENSORS_flow] = {23 , 22, 21, 19, 18, 5, 4, 2,15 ,39 }; // Digital pins for the 10 sensors

// Forward declarations for ISRs
void pulseCounter0();
void pulseCounter1();
void pulseCounter2();
void pulseCounter3();
void pulseCounter4();
void pulseCounter5();
void pulseCounter6();
void pulseCounter7();
void pulseCounter8();
void pulseCounter9();

// Array of ISR function pointers
void (*pulseCounterISRs[NUM_SENSORS_flow])() = {
    pulseCounter0, pulseCounter1, pulseCounter2, pulseCounter3,
    pulseCounter4, pulseCounter5, pulseCounter6, pulseCounter7
    , pulseCounter8, pulseCounter9
    };

void setup() {
   Serial.begin(9600);
   mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART communication
     pinMode(rest_input_auto, INPUT_PULLDOWN);
     pinMode(rest_input_manul, INPUT_PULLDOWN);
   // Initialize each sensor's pin and attach its ISR
  for (int i = 0; i < NUM_SENSORS_flow; i++) {
    totalMilliLitres[i]= EEPROM.read(i);
    ph[i].begin(); // Initialize each sensor
    temperatures[i] = 0; // Set default temperature
    pinMode(sensorPins[i], INPUT_PULLUP); // Set each sensor pin as input with pull-up
    attachInterrupt(digitalPinToInterrupt(sensorPins[i]), pulseCounterISRs[i], FALLING);
  }

}
  void loop() {
 //reset input flow rates 
 if ( digitalRead(rest_input_auto) == HIGH){
  totalMilliLitres[8] = 0; // automated system
 }
  //reset input flow rates 
 if ( digitalRead(rest_input_manul) == HIGH){
  totalMilliLitres[9] = 0; // manul system
 }
 // reset daily total 
  if ( reset_daily_solenoid){
    
    for(int i = 0; i<NUM_SENSORS;i++){// rest the reads for deaily store in sd 

    totalMilliLitres[i] = 0; // rest total system
    EEPROM.write(i, totalMilliLitres[i]);
    EEPROM.commit();
    }
    reset_daily_solenoid=false;
    check_reset_daily_solenoid=true;
 }else{// store values 
  for(int i = 0; i<NUM_SENSORS_flow;i++){
  EEPROM.write(i, totalMilliLitres[i]);
    EEPROM.commit();
  }
 }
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
      mySerial.print(";f[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(float(flowRates[i]), 2);
      mySerial.print(";t[");
      mySerial.print(i);
      mySerial.print("]=");
      mySerial.print(int(totalMilliLitres[i]));
      mySerial.println(";");
    }
      mySerial.print("t[8]=");
      mySerial.print(int(totalMilliLitres[8]));
      mySerial.print(";t[9]=");
      mySerial.print(int(totalMilliLitres[9]));
      mySerial.println(";");
     mySerial.print("check_reset_daily_solenoid = " );
      mySerial.print(check_reset_daily_solenoid);
      mySerial.println(";");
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

 for (int i = 0; i < NUM_SENSORS; i++) {
    // Extract temp
    String temperaturesStr = extractValue(data, "temperatures[" + String(i) + "]=", ";");
    if (temperaturesStr.length() > 0) {
      temperatures[i] = temperaturesStr.toFloat();
      Serial.println("T"+String(i)+temperatures[i]);
    }
     
    }
    // Extract reset_daily_solenoid 
  String reset_daily = extractValue(data, "reset_daily_solenoid", ";");
  if (reset_daily.length() > 0) {
    reset_daily_solenoid = bool(reset_daily.toInt());
  }
}
// Function to extract a value from the data string between specified start and end markers
String extractValue(String data, String startMarker, String endMarker) {
  int startIndex = data.indexOf(startMarker);
  if (startIndex == -1) return "";  // Return empty string if not found

  int valueStart = startIndex + startMarker.length();
  int valueEnd = data.indexOf(endMarker, valueStart);

  if (valueEnd == -1) return "";  // Return empty string if no endMarker found

  return data.substring(valueStart, valueEnd);  // Return the extracted value as string
}
