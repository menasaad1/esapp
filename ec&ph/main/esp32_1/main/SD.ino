void sd() {

  static unsigned long lastSdUpdateTime = 0;

  if (millis() - lastSdUpdateTime > timesave_sd *1000) {   // Process every 60 seconds
    lastSdUpdateTime = millis();

    // Get current date and time
    int year = RTC.getYear();
    int month = RTC.getMonth();
    int day = RTC.getDay();

    // Create directory for the current month
    String monthDir = "/" + String(year) + "-" + String(month);
    if (!SD.exists(monthDir)) {
      if (SD.mkdir(monthDir)) {
        Serial.println("Monthly directory created: " + monthDir);
      } else {
        Serial.println("Error: Failed to create monthly directory.");
        return;
      }
    }

    // Construct daily file name
    String dailyFileName = monthDir + "/" + String(year) + "-" + String(month) + "-" + String(day) + ".csv";

    // Open daily file for writing
    File dailyFile = SD.open(dailyFileName.c_str(), FILE_APPEND);

    Serial.println(dailyFile.size());
    if (dailyFile) {
      // Write headers if the file is new
      if (dailyFile.size() == 0) {
        dailyFile.println("Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Manual,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized,Automized");
        dailyFile.println("cp11,cp11,cp11,cp11,cp11,cp21,cp21,cp21,cp21,cp21,cp31,cp31,cp31,cp31,cp31,cp41,cp41,cp41,cp41,cp41,cp12,cp12,cp12,cp12,cp12,cp22,cp22,cp22,cp22,cp22,cp32,cp32,cp32,cp32,cp32,cp42,cp42,cp42,cp42,cp42");
        dailyFile.println("T11,FR11,HP11,TDS11,TotalLiters11,T21,FR21,HP21,TDS21,TotalLiters21,"
                          "T31,FR31,HP31,TDS31,TotalLiters31,T41,FR41,HP41,TDS41,TotalLiters41,"
                          "T12,FR12,HP12,TDS12,TotalLiters12,T22,FR22,HP22,TDS22,TotalLiters22,"
                          "T32,FR32,HP32,TDS32,TotalLiters32,T42,FR42,HP42,TDS42,TotalLiters42");
      }

      // Write sensor data
      for (int i = 0; i < NUM_SENSORS; i++) {
          if (temperatures[i] <=-10) {
          dailyFile.print("null");
        } else {
          dailyFile.print(temperatures[i]);
        }
   
        dailyFile.print(",");  // Temperature
        dailyFile.print(flowRates[i]);
        dailyFile.print(",");  // Flow Rate
        if (phValues[i] <=0) {
          dailyFile.print("null");
        } else {
          dailyFile.print(phValues[i]);
        }
        dailyFile.print(",");  // pH
        if (tdsValues[i] <=0) {
          dailyFile.print("null");
        } else {
          dailyFile.print(tdsValues[i]);
        }
        dailyFile.print(",");                              // TDS
        dailyFile.print((totalMilliLitres[i]/ 1000.0),3);  // Total liters for this sensor
        if (i < NUM_SENSORS - 1) dailyFile.print(",");     // Comma between sensors
      }

      dailyFile.println();  // Newline after writing data
      dailyFile.close();
      Serial.println("Data written to daily CSV file: " + dailyFileName);
    } else {
      Serial.println("Error: Failed to open daily file for writing.");
    }
  }
}
