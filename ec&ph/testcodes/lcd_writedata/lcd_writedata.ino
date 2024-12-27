#include <U8g2lib.h>
#include <Wire.h>

// Button pins
#define BUTTON_UP    12
#define BUTTON_DOWN  13
#define BUTTON_OK    14
#define BUTTON_BACK  15

// LCD setup (Example for ST7920)
U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, /* clock=E (SCLK) */ 2, /* data=Rw (SID) */ 22, /* cs=CS=rw */ 5, /* reset=RST */ 4);

// Sensor data arrays
#define NUM_SENSORS 8
float tdsValues[NUM_SENSORS] = {0};
float temperatures[NUM_SENSORS] = {0};
float phValues[NUM_SENSORS] = {0};
float flowRates[NUM_SENSORS] = {0};
float totalMilliLitres[NUM_SENSORS] = {0};
unsigned long lastUpdated[NUM_SENSORS] = {0}; // Last update timestamps

// RTC Mockup
unsigned long startTime;

// States
enum State {
  MAIN_MENU,
  VIEW_SENSORS,
  SENSOR_DETAILS,
  SETTINGS,
};
State currentState = MAIN_MENU;

// Menu variables
int mainMenuIndex = 0;     // Main menu selection
int sensorMenuIndex = 0;   // Sensor menu selection
int sensorMenuOffset = 0;  // Offset for scrolling in "View Sensors"

void setup() {
  lcd.begin();
  lcd.setFont(u8g2_font_6x10_tr);
  lcd.clearBuffer();

  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_OK, INPUT_PULLUP);
  pinMode(BUTTON_BACK, INPUT_PULLUP);

  preloadSensorData();
  startTime = millis(); // Mock RTC start time
}

void loop() {
  handleButtons();
  updateSensorData();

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
  unsigned long elapsedSeconds = (millis() - startTime) / 1000;
  unsigned int hours = (elapsedSeconds / 3600) % 24;
  unsigned int minutes = (elapsedSeconds / 60) % 60;
  unsigned int seconds = elapsedSeconds % 60;
  char buffer[9];
  sprintf(buffer, "%02d:%02d:%02d", hours, minutes, seconds);
  return String(buffer);
}

// Preload sensor data and timestamps
void preloadSensorData() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    tdsValues[i] = random(100, 500) / 10.0;
    temperatures[i] = random(20, 30);
    phValues[i] = random(6, 8) + random(0, 10) / 10.0;
    flowRates[i] = random(0, 100) / 10.0;
    totalMilliLitres[i] = random(1000, 5000);
    lastUpdated[i] = millis() - random(0, 30000); // Random last update time
  }
}

// Randomly update sensor data
void updateSensorData() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    if (millis() - lastUpdated[i] > random(5000, 15000)) { // Random interval for update
      tdsValues[i] = random(100, 500) / 10.0;
      temperatures[i] = random(20, 30);
      phValues[i] = random(6, 8) + random(0, 10) / 10.0;
      flowRates[i] = random(0, 100) / 10.0;
      totalMilliLitres[i] += flowRates[i] * 0.1; // Increment total flow
      lastUpdated[i] = millis();
    }
  }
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
  lcd.sendBuffer();
}

// Display sensor details with last update and total flow
void displaySensorDetails() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print("Sensor ");
  lcd.print(sensorMenuIndex + 1);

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
  lcd.print(flowRates[sensorMenuIndex]);
  lcd.print(" L/min");

  lcd.setCursor(0, 60);
  lcd.print("Total: ");
  lcd.print(totalMilliLitres[sensorMenuIndex]);
  lcd.print(" mL");

  lcd.setCursor(60, 60);
  lcd.print("Last Update: ");
  lcd.print(getCurrentTime());

  lcd.sendBuffer();
}

// Display settings menu
void displaySettingsMenu() {
  lcd.clearBuffer();
  lcd.setCursor(0, 10);
  lcd.print("Settings");
  lcd.sendBuffer();
}
