#define NUM_SENSORS 8 // Number of sensors

// Arrays to store data for each sensor
volatile int pulseCounts[NUM_SENSORS] = {0};     // Pulse counts for each sensor
float flowRates[NUM_SENSORS] = {0};              // Flow rates in mL/s
unsigned long totalMilliLitres[NUM_SENSORS] = {0}; // Total volume in mL
unsigned long oldTime = 0;                       // Timer for processing data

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
    pulseCounter4, pulseCounter5, pulseCounter6, pulseCounter7};

void setup() {
  Serial.begin(9600);
  Serial.println("YFS201 Multi-Sensor Flow Test");

  // Initialize each sensor's pin and attach its ISR
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(sensorPins[i], INPUT_PULLUP); // Set each sensor pin as input with pull-up
    attachInterrupt(digitalPinToInterrupt(sensorPins[i]), pulseCounterISRs[i], FALLING);
  }
}

void loop() {
  if (millis() - oldTime > 1000) { // Process every 1 second
    oldTime = millis();

    // Process data for all sensors
    for (int i = 0; i < NUM_SENSORS; i++) {
      calculateFlow(i); // Call the method for each sensor
    }

    printSensorData(); // Call the method to display the results
  }
}

// **Method** to calculate flow rate and total volume for a given sensor
void calculateFlow(int sensorIndex) {
  // Calculate flow rate in mL/s
  flowRates[sensorIndex] = (pulseCounts[sensorIndex] / 7.5) * 1000.0 / 60.0;

  // Add to total volume
  totalMilliLitres[sensorIndex] += flowRates[sensorIndex];

  // Reset pulse count for the next interval
  pulseCounts[sensorIndex] = 0;
}

// **Method** to display flow rates and total volumes for all sensors
void printSensorData() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(": Flow Rate = ");
    Serial.print(flowRates[i], 2); // 2 decimal places
    Serial.print(" mL/s, Total = ");
    Serial.print(float(totalMilliLitres[i]),1);
    Serial.println(" mL");
  }
  Serial.println("-------------------------------------");
}

// **ISRs for Each Sensor**
void pulseCounter0() { pulseCounts[0]++; }
void pulseCounter1() { pulseCounts[1]++; }
void pulseCounter2() { pulseCounts[2]++; }
void pulseCounter3() { pulseCounts[3]++; }
void pulseCounter4() { pulseCounts[4]++; }
void pulseCounter5() { pulseCounts[5]++; }
void pulseCounter6() { pulseCounts[6]++; }
void pulseCounter7() { pulseCounts[7]++; }
