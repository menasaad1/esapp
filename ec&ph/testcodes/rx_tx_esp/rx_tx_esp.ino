#include <SPI.h>
#include <SD.h>
#include <U8g2lib.h>
#include <Wire.h>

// Define custom TX and RX pins
#define TX_PIN 25  // Transmit Pin
#define RX_PIN 26  // Receive Pin

// SD card CS pin
// Custom SPI pins
#define SD_CS_PIN 15  // CS Pin
#define SD_MOSI 23    // MOSI Pin
#define SD_MISO 19    // MISO Pin
#define SD_SCK 18     // SCK Pin

// LCD setup (Example for ST7920)
U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, /* clock=E (SCLK) */ 2, /* data=Rw (SID) */ 22, /* cs=CS=rw */ 5, /* reset=RST */ 4);

// Arrays to store parsed sensor data
#define MAX_SENSORS 8
float tdsValues[MAX_SENSORS] = {0};
float temperatures[MAX_SENSORS] = {0};
int sensorCount = 0;  // Track number of sensors

// File handle for SD card
File dataFile;

// Create a HardwareSerial object for custom TX/RX
HardwareSerial mySerial(1);  // UART1

void setup() {
  Serial.begin(9600);  // Debugging on Serial Monitor
  mySerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);  // Initialize UART

  // Initialize SD card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD card initialization failed!");
    while (1);
  }

  Serial.println("Receiver: Listening for data via RX.");
  
  // Open or create the file
  dataFile = SD.open("/sensor_data.csv", FILE_WRITE);

  // Write header to the file if it’s empty
  if (dataFile && dataFile.size() == 0) {
    dataFile.println("Sensor,Temperature (°C),TDS (ppm)");
    dataFile.close();
    Serial.println("SD card file header written.");
  }

  // Initialize the LCD
  lcd.begin();
  lcd.setContrast(128);  // Adjust contrast for better visibility
}

void loop() {
  if (mySerial.available()) {
    // Read incoming data string from TX
    String receivedData = mySerial.readStringUntil('\n');

    // Print received data to Serial Monitor
    Serial.println("Data Received: " + receivedData);

    // Parse the received data
    parseAndStoreData(receivedData);

    // Save the parsed data to SD card
    saveDataToSD();

    // Display data on LCD
    displayDataOnLCD();
  } else {
    Serial.println("Data not Received.");
  }
}

// Parse received string and store in arrays
void parseAndStoreData(String data) {
  sensorCount = 0;  // Reset sensor count
  int start = 0;
  int end = data.indexOf(';');

  while (end != -1 && sensorCount < MAX_SENSORS) {
    // Extract substring for one sensor
    String sensorData = data.substring(start, end);

    // Split into temperature and TDS
    int separator = sensorData.indexOf(':');
    if (separator != -1) {
      temperatures[sensorCount] = sensorData.substring(0, separator).toFloat();
      tdsValues[sensorCount] = sensorData.substring(separator + 1).toFloat();
      sensorCount++;
    }

    // Move to the next sensor data
    start = end + 1;
    end = data.indexOf(';', start);
  }
}

// Save data to SD card
void saveDataToSD() {
  dataFile = SD.open("/sensor_data.csv", FILE_APPEND);
  if (dataFile) {
    for (int i = 0; i < sensorCount; i++) {
      dataFile.print(i + 1);  // Sensor number
      dataFile.print(",");
      dataFile.print(temperatures[i], 2);  // Temperature
      dataFile.print(",");
      dataFile.println(tdsValues[i], 2);  // TDS
    }
    dataFile.close();
    Serial.println("Data saved to SD card.");
  } else {
    Serial.println("Failed to open file for writing.");
  }
}

// Function to display parsed data on the LCD
void displayDataOnLCD() {
  lcd.clearBuffer();  // Clear the display buffer
  lcd.setFont(u8g2_font_ncenB08_tr);  // Set a readable font

  // Display header
  lcd.drawStr(0, 10, "Sensor Data:");

  // Loop through sensor data and display it
  for (int i = 0; i < sensorCount; i++) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "S%d: T=%.2fC, TDS=%.2fppm", 
             i + 1, temperatures[i], tdsValues[i]);
    lcd.drawStr(0, 20 + (i * 10), buffer);  // Position each line
  }

  lcd.sendBuffer();  // Update the display with new data
}
