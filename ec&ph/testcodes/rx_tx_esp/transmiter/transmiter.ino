// Define custom TX and RX pins
#define TX_PIN 17  // Transmit Pin
#define RX_PIN 16  // Receive Pin

// Sensor data arrays (simulated for this example)
#define NUM_SENSORS 8
float tdsValues[NUM_SENSORS] = {100.5, 150.2, 110.8, 95.3, 200.1, 180.4, 170.7, 160.9};
float temperatures[NUM_SENSORS] = {25.3, 26.1, 24.8, 23.5, 27.2, 28.0, 29.4, 25.9};

// Create a HardwareSerial object for custom TX/RX
HardwareSerial mySerial(1);  // UART1

void setup() {
  Serial.begin(9600);  // For debugging on Serial Monitor
  mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART

  Serial.println("Transmitter: Sending data via TX.");
}

void loop() {
  // Send sensor data via UART
  String dataToSend = "";

  for (int i = 0; i < NUM_SENSORS; i++) {
    // Append temperature and TDS for each sensor
    dataToSend += String(temperatures[i], 2) + ":" + String(tdsValues[i], 2) + ";";
  }

  // Print data to Serial Monitor
  Serial.println("Data Sent: " + dataToSend);

  // Send data over UART
  mySerial.println(dataToSend);

  delay(2000);  // Send data every 2 seconds
}
