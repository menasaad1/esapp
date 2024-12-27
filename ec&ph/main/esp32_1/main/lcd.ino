void LCD(){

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
    case SETTINGS:
      displaySettingsMenu();
      break;
  }

}
// Mock RTC to simulate real-time clock
String getCurrentTime() {
  char buffer[9];
  sprintf(buffer, "%02d:%02d:%02d",RTC.getHours(), RTC.getMinutes(), RTC.getSeconds());
  return String(buffer);
}


// Handle button inputs
void handleButtons() {
  if (digitalRead(BUTTON_UP) == LOW) {
    if (currentState == MAIN_MENU) {
      mainMenuIndex = (mainMenuIndex - 1 + 2) % 2; // Two main menu options
    } else if (currentState == VIEW_SENSORS) {
      sensorMenuIndex = (sensorMenuIndex - 1 + NUM_SENSORS) % NUM_SENSORS;
      if (sensorMenuIndex < sensorMenuOffset) sensorMenuOffset = sensorMenuIndex;
    }
    delay(150);
  }

  if (digitalRead(BUTTON_DOWN) == LOW) {
    if (currentState == MAIN_MENU) {
      mainMenuIndex = (mainMenuIndex + 1) % 2; // Two main menu options
    } else if (currentState == VIEW_SENSORS) {
      sensorMenuIndex = (sensorMenuIndex + 1) % NUM_SENSORS;
      if (sensorMenuIndex >= sensorMenuOffset + 4) sensorMenuOffset++;
    }
    delay(150);
  }

  if (digitalRead(BUTTON_OK) == LOW) {
    if (currentState == MAIN_MENU) {
      currentState = (mainMenuIndex == 0) ? VIEW_SENSORS : SETTINGS;
    } else if (currentState == VIEW_SENSORS) {
      currentState = SENSOR_DETAILS;
    }
    delay(150);
  }

  if (digitalRead(BUTTON_BACK) == LOW) {
    if (currentState == SENSOR_DETAILS || currentState == SETTINGS) {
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
  lcd.print((mainMenuIndex == 1) ? "> Settings" : "  Settings");
  lcd.sendBuffer();
}

// Display sensor menu with scrolling
void displaySensorMenu() {
  lcd.clearBuffer();
  for (int i = 0; i < 4; i++) { // Show 4 sensors at a time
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
  lcd.print("Sensor " );
  lcd.print(sensorMenuIndex + 1);
  lcd.print("lasttime");
  lcd.print(getCurrentTime());

  lcd.setCursor(0, 20);
  lcd.print("TDS: ");
  lcd.print(tdsValues[sensorMenuIndex]);
  lcd.print(" mg/L");

  lcd.setCursor(0, 30);
  lcd.print("Temp: ");
  lcd.print(temperatures[sensorMenuIndex]);
  lcd.print(" °C");

  lcd.setCursor(0, 40);
  lcd.print("pH: ");
  lcd.print(phValues[sensorMenuIndex]);

  lcd.setCursor(0, 50);
  lcd.print("Flow: ");
  lcd.print( (flowRates[sensorMenuIndex] * 60.0) / 1000.0);
  lcd.print(" L/min");

  lcd.setCursor(0, 60);
  lcd.print("Total: ");
  lcd.print(totalMilliLitres[sensorMenuIndex]/ 1000.0,3);
  lcd.print(" L");


  lcd.sendBuffer();
}

// Display settings menu
void displaySettingsMenu() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print("Settings");
  lcd.sendBuffer();
}
