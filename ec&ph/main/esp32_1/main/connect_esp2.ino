void connect_esp2(){

  while (mySerial.available()) {
    String incomingData = mySerial.readStringUntil('\n');  // Read incoming data line by line
    parseData(incomingData);  // Parse the received data
  }

  // Debugging: Print the values stored in the arrays
  // for (int i = 0; i < NUM_SENSORS; i++) {
  //   Serial.print("tdsValues[");
  //   Serial.print(i);
  //   Serial.print("] = ");
  //   Serial.print(tdsValues[i], 2);
  //   Serial.print(", temperatures[");
  //   Serial.print(i);
  //   Serial.print("] = ");
  //   Serial.println(temperatures[i], 2);
  // }

}

void parseData(String data) {
 //  Serial.println("T:"+data);
  int startIndex = 0;
  while ((startIndex = data.indexOf("tdsValues[", startIndex)) != -1) {
    int sensorIndex = data.substring(startIndex + 10, data.indexOf("]", startIndex)).toInt();
    float tdsValue = data.substring(data.indexOf("=", startIndex) + 1, data.indexOf(";", startIndex)).toFloat();

    int tempStartIndex = data.indexOf("temperatures[", startIndex);
    float temperatureValue = data.substring(data.indexOf("=", tempStartIndex) + 1, data.indexOf(";", tempStartIndex)).toFloat();

    if (sensorIndex >= 0 && sensorIndex < NUM_SENSORS) {
      tdsValues[sensorIndex] = tdsValue;         // Store TDS value in array
      temperatures[sensorIndex] = temperatureValue;  // Store temperature value in array
    }

    startIndex = tempStartIndex + 1;  // Move to the next segment
  }

}