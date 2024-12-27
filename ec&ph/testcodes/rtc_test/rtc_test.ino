#include <Wire.h>
#include <I2C_RTC.h>

// Define pins as variables for flexibility
int SDA_PIN = 21; // Default SDA pin
int SCL_PIN = 22; // Default SCL pin

static PCF8563 RTC;

void setup() {
  // Initialize Serial communication
  Serial.begin(115200);
  while (!Serial);

  // Print current pin configuration
  Serial.println("Initializing RTC with pins:");
  Serial.print("SDA: ");
  Serial.println(SDA_PIN);
  Serial.print("SCL: ");
  Serial.println(SCL_PIN);

  // Initialize I2C with variable pins
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize RTC
  if (!RTC.begin()) {
    Serial.println("Failed to initialize PCF8563 RTC! Check connections.");
    while (1); // Halt if RTC is not detected
  }

  Serial.println("\n*** RTC PCF8563 Initialized ***");

  // Automatically set time using compile-time macros
  const char* date = __DATE__; // e.g., "Dec 20 2024"
  const char* time = __TIME__; // e.g., "12:34:56"

  // Parse date
  int day = atoi(date + 4);
  int year = atoi(date + 7);
  int month =
      (strncmp(date, "Jan", 3) == 0) ? 1 :
      (strncmp(date, "Feb", 3) == 0) ? 2 :
      (strncmp(date, "Mar", 3) == 0) ? 3 :
      (strncmp(date, "Apr", 3) == 0) ? 4 :
      (strncmp(date, "May", 3) == 0) ? 5 :
      (strncmp(date, "Jun", 3) == 0) ? 6 :
      (strncmp(date, "Jul", 3) == 0) ? 7 :
      (strncmp(date, "Aug", 3) == 0) ? 8 :
      (strncmp(date, "Sep", 3) == 0) ? 9 :
      (strncmp(date, "Oct", 3) == 0) ? 10 :
      (strncmp(date, "Nov", 3) == 0) ? 11 :
      12;

  // Parse time
  int hour = atoi(time);
  int minute = atoi(time + 3);
  int second = atoi(time + 6);

  // Set RTC
  RTC.setYear(year);
  RTC.setMonth(month);
  RTC.setDay(day);
  RTC.setHours(hour);
  RTC.setMinutes(minute);
  RTC.setSeconds(second);

  Serial.println("RTC time set to compile-time!");
}

void loop() {
  // Display current date and time
  Serial.print("Date: ");
  Serial.printf("%02d-%02d-%04d", RTC.getDay(), RTC.getMonth(), RTC.getYear());
  Serial.print(" | Time: ");
  Serial.printf("%02d:%02d:%02d\n", RTC.getHours(), RTC.getMinutes(), RTC.getSeconds());

  delay(1000);
}
