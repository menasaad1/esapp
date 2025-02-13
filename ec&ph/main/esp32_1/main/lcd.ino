void LCD() {

  handleButtons();


  switch (currentState) {
    case MAIN_MENU:
      displayMainMenu();
      break;
    case VIEW_SENSORS:
      displaySensorMenu();
      break;
    case SENSOR_DETAILS:
      displaySensorDetails();
      break;
    case SENSOR_Avilable:
      displaysensoravalibleMenu();
      break;
      case SETTINGS:
        displaysettingmenu()
      break;
  }
}
// Mock RTC to simulate real-time clock
String getCurrentTime() {
  char buffer[9];
  sprintf(buffer, "%02d:%02d:%02d", RTC.getHours(), RTC.getMinutes(), RTC.getSeconds());
  return String(buffer);
}


// Handle button inputs
void handleButtons() {
  if (digitalRead(BUTTON_UP) == HIGH) {
    if (currentState == MAIN_MENU) {
      mainMenuIndex = (mainMenuIndex - 1 + 2) % 3;  // 3 main menu options
    } else if (currentState == VIEW_SENSORS) {
      sensorMenuIndex = (sensorMenuIndex - 1 + NUM_SENSORS) % NUM_SENSORS;
      if (sensorMenuIndex < sensorMenuOffset) sensorMenuOffset = sensorMenuIndex;
    }
    delay(150);
  }

  if (digitalRead(BUTTON_DOWN) == HIGH) {
    if (currentState == MAIN_MENU) {
      mainMenuIndex = (mainMenuIndex + 1) % 3;  // 3 main menu options
    } else if (currentState == VIEW_SENSORS) {
      sensorMenuIndex = (sensorMenuIndex + 1) % NUM_SENSORS;
      if (sensorMenuIndex >= sensorMenuOffset + 4) sensorMenuOffset++;
    }
    delay(150);
  }

  if (digitalRead(BUTTON_OK) == HIGH) {
    if (currentState == MAIN_MENU) {
      currentState = (mainMenuIndex == 0) ? VIEW_SENSORS : SENSOR_Avilable;
    } else if (currentState == VIEW_SENSORS) {
      currentState = SENSOR_DETAILS;
    }
    

    EEPROM.write(0, timesave_sd);
    EEPROM.commit();
    delay(150);
  }

  if (digitalRead(BUTTON_BACK) == HIGH) {
    if (currentState == SENSOR_DETAILS || currentState == SENSOR_Avilable) {
      currentState = MAIN_MENU;
    } else if (currentState == VIEW_SENSORS) {
      currentState = MAIN_MENU;
    }
    delay(150);
  }
}

// Display main menu
void displayMainMenu() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print((mainMenuIndex == 0) ? "> View Sensors" : "  View Sensors");
  lcd.setCursor(0, 20);
  lcd.print((mainMenuIndex == 1) ? "> Sensor state" : "  Sensor state");
   lcd.setCursor(0, 30);
  lcd.print((mainMenuIndex == 2) ? "> Setting" : "  Setting");
  
  lcd.sendBuffer();
}

// Display sensor menu with scrolling
void displaySensorMenu() {
  lcd.clearBuffer();
  for (int i = 0; i < 4; i++) {  // Show 4 sensors at a time
    int sensorIndex = (i + sensorMenuOffset) % NUM_SENSORS;
    lcd.setCursor(0, 10 + (i * 10));
    lcd.print((sensorIndex == sensorMenuIndex) ? "> " : "  ");
    lcd.print("Sensor ");
    lcd.print(sensorIndex + 1);
  }
  lcd.setCursor(0, 10 + (4 * 10));
  lcd.print("date ");
  lcd.printf("%02d-%02d-%04d", RTC.getDay(), RTC.getMonth(), RTC.getYear());
  lcd.setCursor(0, 10 + (5 * 10));
  lcd.print("time ");
  lcd.print(getCurrentTime());
  lcd.sendBuffer();
}

// Display sensor details with last update and total flow
void displaySensorDetails() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print("Sensor ");
  lcd.print(sensorMenuIndex + 1);
  lcd.print("lasttime");
  lcd.print(getCurrentTime());

  lcd.setCursor(0, 20);
  lcd.print("TDS: ");
  if (tdsValues[sensorMenuIndex] >= 0) {
    lcd.print(tdsValues[sensorMenuIndex]);
  } else {
    lcd.print("null");
  }
  lcd.print(" mg/L");

  lcd.setCursor(0, 30);
  lcd.print("Temp: ");
  if (temperatures[sensorMenuIndex] >= -40) {
    lcd.print(temperatures[sensorMenuIndex]);
  } else {
    lcd.print("null");
  }
  lcd.print(" °C");

  lcd.setCursor(0, 40);
  lcd.print("pH: ");
  if (phValues[sensorMenuIndex] > 0) {
    lcd.print(phValues[sensorMenuIndex]);
  } else {
    lcd.print("null");
  }


  lcd.setCursor(0, 50);
  lcd.print("Flow: ");
  lcd.print( (flowRates[sensorMenuIndex]));
  lcd.print(" ml/s");

  lcd.setCursor(0, 60);
  lcd.print("Total: ");
  lcd.print(totalMilliLitres[sensorMenuIndex]/ 1000.0,3);
  lcd.print(" L");


  lcd.sendBuffer();
}

// Display sensoravalible menu
void displaysensoravalibleMenu() {
  lcd.clearBuffer();
  lcd.setCursor(0, 7);
  lcd.print("sensors avalibale");
  for (int i = 0; i < NUM_SENSORS; i++) {
    lcd.setCursor(0, 14 + (i * 7));
    lcd.print("Sensor ");
    lcd.print(i + 1);

    if (phValues[i] >= 0) {
      lcd.print(" PH");
    } else {
      lcd.print("      ");
    }

    if (tdsValues[i] >= 0) {
      lcd.print(",tds");
    } else {
      lcd.print("      ");
    }
    if (temperatures[i] >-10) {
      lcd.print(",temp ");
    } else {
      lcd.print("      ");
    }
  }



  lcd.sendBuffer();
}
// setting menu
void displaysettingmenu() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print(" set time to save in sd card ");
  lcd.setCursor(0, 20);
  lcd.print( "num of min ");
  lcd.sendBuffer();
}
