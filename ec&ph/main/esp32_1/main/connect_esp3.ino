void connect_esp3() {

  while (mySerial2.available()) {
    String incomingData2 = mySerial2.readStringUntil('\n');  // Read incoming data line by line
    parseData2(incomingData2);                               // Parse the received data
    
  }
}

// Function to parse the received data and store it in arrays
void parseData2(String data) {

  // Extract phValue, flowRates, and totalMilliLitres using delimiters
  for (int i = 0; i < NUM_SENSORS; i++) {
    // Extract phValue
    String phValueStr = extractValue(data, "phValue[" + String(i) + "]=", ";");
    if (phValueStr.length() > 0) {
      phValues[i] = phValueStr.toFloat();
    }

    // Extract flowRate
    String flowRateStr = extractValue(data, "flowRates[" + String(i) + "]=", ";");
    if (flowRateStr.length() > 0) {
      flowRates[i] = flowRateStr.toFloat();
    }

    // Extract totalMilliLitres
    String totalMilliLitresStr = extractValue(data, "totalMilliLitres[" + String(i) + "]=", ";");
    if (totalMilliLitresStr.length() > 0) {
      totalMilliLitres[i] = totalMilliLitresStr.toFloat();
    }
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


void send_temp_to_esp3() {
  for (int i = 0; i < NUM_SENSORS; i++) {

    // Transmit data using the same variable names
    mySerial2.print("temperatures[");
    mySerial2.print(i);
    mySerial2.print("]=");
    mySerial2.print(temperatures[i], 2);
    mySerial2.println(";");
  }
}
