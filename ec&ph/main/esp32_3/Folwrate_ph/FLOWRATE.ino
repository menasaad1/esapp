 void FlowRates(){
 
 if (millis() - oldTimeflowrate > 1000) { // Process every 1 second
    oldTimeflowrate = millis();

    // Process data for all sensors
    for (int i = 0; i < NUM_SENSORS; i++) {
      calculateFlow(i); // Call the method for each sensor
    }

  //  printSensorData(); // Call the method to display the results
  }
 }

 // **Method** to calculate flow rate and total volume for a given sensor
void calculateFlow(int sensorIndex) {
  // Calculate flow rate in mL/s
  flowRates[sensorIndex] = (pulseCounts[sensorIndex] / 7.5) ;

   // Calculate flow rate in L/min
  totalMilliLitres[sensorIndex] += (flowRates[sensorIndex] ) / 60.0;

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
    Serial.print(" l/m, Total = ");
    Serial.print(totalMilliLitres[i] / 1000.0, 2);
    Serial.println(" L");
  }
  Serial.println("-------------------------------------");
}

void pulseCounter0() { pulseCounts[0]++; }
void pulseCounter1() { pulseCounts[1]++; }
void pulseCounter2() { pulseCounts[2]++; }
void pulseCounter3() { pulseCounts[3]++; }
void pulseCounter4() { pulseCounts[4]++; }
void pulseCounter5() { pulseCounts[5]++; }
void pulseCounter6() { pulseCounts[6]++; }
void pulseCounter7() { pulseCounts[7]++; }