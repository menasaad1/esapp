#include <SPI.h>
#include <SD.h>

// SD card CS pin
#define SD_CS_PIN 5

// File handle
File dataFile;

// Sensor data arrays (simulated here for example)
#define NUM_SENSORS 8
float tdsValues[NUM_SENSORS] = {100.5, 150.2, 110.8, 95.3, 200.1, 180.4, 170.7, 160.9};
float temperatures[NUM_SENSORS] = {25.3, 26.1, 24.8, 23.5, 27.2, 28.0, 29.4, 25.9};

void setup() {
  Serial.begin(115200);

  // Initialize SD card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD card initialization failed!");
    while (1);
  }
  Serial.println("SD card initialized.");

  // Open or create the file
  dataFile = SD.open("/sensor_data.csv", FILE_WRITE);

  // Write header to the file if it’s empty
  if (dataFile && dataFile.size() == 0) {
    dataFile.println("Sensor,Temperature (°C),TDS (ppm)");
    dataFile.close();
    Serial.println("File header written.");
  }
}

void loop() {
  // Open the file for appending
  dataFile = SD.open("/sensor_data.csv", FILE_APPEND);
  if (dataFile) {
    // Log sensor data
    for (int i = 0; i < NUM_SENSORS; i++) {
      dataFile.print(i + 1);  // Sensor number
      dataFile.print(",");
      dataFile.print(temperatures[i], 2);  // Temperature
      dataFile.print(",");
      dataFile.println(tdsValues[i], 2);  // TDS
    }
    dataFile.close();  // Close the file after writing
    Serial.println("Data written to SD card.");
  } else {
    Serial.println("Failed to open file for writing.");
  }

  // Delay to simulate periodic data logging
  delay(5000);  // Log every 5 seconds
}
