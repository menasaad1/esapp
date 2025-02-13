void connect_esp3() {

  
  while (mySerial2.available()) {
    String incomingData2 = mySerial2.readStringUntil('\n');  // Read incoming data line by line
    Serial.print(incomingData2);
    parseData2(incomingData2);                               // Parse the received data
   
  }
    // Debugging: Print the values stored in the arrays
  
     printda();

}
void printda(){
          Serial.println(" ");
     for (int i = 0; i < 10 ; i++) {

    Serial.print("totalMilliLitres[");
    Serial.print(i);
    Serial.print("] = ");
    Serial.println(totalMilliLitres[i], 2);
     Serial.print("flowRates[");
    Serial.print(i);
    Serial.print("] = ");
    Serial.println(float(flowRates[i]), 2);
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
    String flowRateStr = extractValue(data, "f[" + String(i) + "]=", ";");
    if (flowRateStr.length() > 0) {
      flowRates[i] = flowRateStr.toFloat();
    }

    // Extract totalMilliLitres
    String totalMilliLitresStr = extractValue(data, "t[" + String(i) + "]=", ";");
    if (totalMilliLitresStr.length() > 0) {
      totalMilliLitres[i] = totalMilliLitresStr.toInt();
    }
  }
  // Extract totalMilliLitres  input automated
  String totalMilliLitresStr1 = extractValue(data, "t[" + String(8) + "]=", ";");
  if (totalMilliLitresStr1.length() > 0) {
    totalMilliLitres[8] = totalMilliLitresStr1.toInt();
  }
  // Extract totalMilliLitres input manul
  String totalMilliLitresStr2 = extractValue(data, "t[" + String(9) + "]=", ";");
  if (totalMilliLitresStr2.length() > 0) {
    totalMilliLitres[9] = totalMilliLitresStr2.toInt();
  }
  // Extract check_reset_daily_solenoid 
  String check_reset_daily = extractValue(data, "check_reset_daily_solenoid", ";");
  if (check_reset_daily.length() > 0) {
  check_reset_daily_solenoid = bool(check_reset_daily.toInt());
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
