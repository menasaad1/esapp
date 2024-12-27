#include <SPI.h>
#include <SD.h>

// SD card CS pin
// Custom SPI pins
#define SD_CS_PIN 15  // CS Pin
#define SD_MOSI 23    // MOSI Pin
#define SD_MISO 19    // MISO Pin
#define SD_SCK 18     // SCK Pin

SPIClass spi(VSPI);  // Create a custom SPI instance


// File handle
File dataFile;

unsigned long oldTimesd = 0;     // Timer for processing dat

//connect esp2
#define RX_PIN2 16
#define TX_PIN2 17
//connect esp3
#define RX_PIN3 26
#define TX_PIN3 25
HardwareSerial mySerial(1);  // Use UART1 for communication
HardwareSerial mySerial2(2);  // Use UART1\ for communication
#define NUM_SENSORS 8 // Number of sensors
float tdsValues[NUM_SENSORS] = {0};      // TDS readings
float temperatures[NUM_SENSORS] = {0};  // Temperature readings
float phValues[NUM_SENSORS] = {0};  // phValues readings
float flowRates[NUM_SENSORS] = {0};  // flowRates readings
float totalMilliLitres[NUM_SENSORS] = {0};  // totalMilliLitres readings
unsigned long oldTimeconnectesp = 0;

// lcd 
#include <U8g2lib.h>
#include <Wire.h>

// Button pins
#define BUTTON_UP    12
#define BUTTON_DOWN  13
#define BUTTON_OK    14
#define BUTTON_BACK  27

// LCD setup (Example for ST7920)
U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, /* clock=E (SCLK) */ 2, /* data=Rw (SID) */ 22, /* cs=CS=rw */ 5, /* reset=RST */ 4);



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


///rtc

#include <I2C_RTC.h>

// Define pins as variables for flexibility
int SDA_PIN = 33; // Default SDA pin
int SCL_PIN = 32; // Default SCL pin

static PCF8563 RTC;


void setup() {
  Serial.begin(9600);
  // Initialize SPI with custom pins
  spi.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS_PIN);

  // Initialize SD card
  if (!SD.begin(SD_CS_PIN, spi)) {
    Serial.println("SD card initialization failed!");
    while (1);
  }
  Serial.println("SD card initialized.");

  // Open or create the file
  dataFile = SD.open("/sensor_data.csv", FILE_WRITE);

  // Write header to the file if it’s empty
  if (dataFile && dataFile.size() == 0) {
    dataFile.println(" ,Temp(°C), TDS (mg/L), PH , Flow Rate(L/min) , Total(L) ");
    dataFile.close();
    Serial.println("File header written.");
  }

 mySerial.begin(115200, SERIAL_8N1, RX_PIN2, TX_PIN2);  // Initialize UART communication to  esp 2
  mySerial2.begin(115200, SERIAL_8N1, RX_PIN3, TX_PIN3);  // Initialize UART communication to  esp 3
  Serial.println("TDS and Temperature Receiver ESP32 Started");
  
 //
  lcd.begin();
  lcd.setFont(u8g2_font_6x10_tr);
  lcd.clearBuffer();

  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_OK, INPUT_PULLUP);
  pinMode(BUTTON_BACK, INPUT_PULLUP);

  startTime = millis(); // Mock RTC start time

  //
   //Initialize I2C with variable pins
  Wire.begin(SDA_PIN, SCL_PIN);
if (!RTC.begin()) {
    Serial.println("Failed to initialize PCF8563 RTC! Check connections.");
    while (1); // Halt if RTC is not detected
  }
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
  sd();
  LCD();
  if (millis() - oldTimeconnectesp > 1000) { // Process every 1 second
  oldTimeconnectesp = millis();
 connect_esp2();
 connect_esp3();
 send_temp_to_esp3();
  }
}



