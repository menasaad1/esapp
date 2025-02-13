#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <WebServer.h>
#include <EEPROM.h>
// SD card CS pin
// Custom SPI pins
#define SD_CS_PIN 5  // CS Pin 15
#define SD_MOSI 19    // MOSI Pin 23
#define SD_MISO 21    // MISO Pin 19
#define SD_SCK 18     // SCK Pin

SPIClass spi(VSPI);  // Create a custom SPI instance

// Web server instance
WebServer server(80);

// Access Point credentials
const char* ap_ssid = "ESP32-AccessPoint";
const char* ap_password = "12345678"; // At least 8 characters
// File handle
File dataFile;

unsigned long oldTimesd = 0;     // Timer for processing dat

//connect esp2
#define RX_PIN2 16
#define TX_PIN2 17
//connect esp3
#define RX_PIN3 25
#define TX_PIN3 26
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
U8G2_ST7920_128X64_F_SW_SPI lcd(U8G2_R0, /* clock=E (SCLK) */ 2, /* data=Rw (SID) */ 22, /* cs=CS=rw */ 15, /* reset=RST */ 4);



// RTC Mockup
unsigned long startTime;

// States
enum State {
  MAIN_MENU,
  VIEW_SENSORS,
  SENSOR_DETAILS,
  SENSOR_Avilable,
  SETTINGS,
};
State currentState = MAIN_MENU;

// Menu variables
int mainMenuIndex = 0;     // Main menu selection
int sensorMenuIndex = 0;   // Sensor menu selection
int sensorMenuOffset = 0;  // Offset for scrolling in "View Sensors"

int timesave_sd = EEPROM.read(0);
///rtc

#include <I2C_RTC.h>

// Define pins as variables for flexibility
int SDA_PIN = 32; // Default SDA pin
int SCL_PIN = 33; // Default SCL pin
int hours,minutes,seconds,day,month,year;
static PCF8563 RTC;
#define SOLENOID_PIN 23      // Solenoid valve control pin
 bool reset_daily_solenoild =false;
bool check_reset_daily_solenoid =false;
void setup() {
  Serial.begin(9600);
  // Initialize SPI with custom pins
  spi.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS_PIN);   
   // Start the Access Point
    WiFi.softAP(ap_ssid, ap_password);
 // Set up web server routes
    server.on("/", HTTP_GET, listFiles);  // List all files and folders
    server.on("/download", HTTP_GET, handleFileDownload);  // Download a specific file

    server.begin();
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

  pinMode(BUTTON_UP, INPUT_PULLDOWN);
  pinMode(BUTTON_DOWN, INPUT_PULLDOWN);
  pinMode(BUTTON_OK, INPUT_PULLDOWN);
  pinMode(BUTTON_BACK, INPUT_PULLDOWN);
  pinMode(SOLENOID_PIN, OUTPUT);
  startTime = millis(); // Mock RTC start time

  //
   //Initialize I2C with variable pins
  Wire.begin(SDA_PIN, SCL_PIN);
// if (!RTC.begin()) {
//     Serial.println("Failed to initialize PCF8563 RTC! Check connections.");
//     while (1); // Halt if RTC is not detected
//   }
 RTC.begin();

    Serial.print("Is Clock Running: ");
    if (RTC.isRunning())
    {
        Serial.println("Yes");
        switch (RTC.getWeek())
        {
            case 1: Serial.print("MON");
            break;
            case 2: Serial.print("TUE");
            break;
            case 3: Serial.print("WED");
            break;
            case 4: Serial.print("THU");
            break;
            case 5: Serial.print("FRI");
            break;
            case 6: Serial.print("SAT");
            break;
            case 7: Serial.print("SUN");
            break;
        }
		Serial.print(" ");
		
		day=RTC.getDay();
		month=RTC.getMonth();
		year=RTC.getYear();

		if(day<10)
			Serial.print("0");

		Serial.print(RTC.getDay());
		Serial.print("-");
		if(month<10)
			Serial.print("0");
		Serial.print(RTC.getMonth());
		Serial.print("-");
		Serial.print(RTC.getYear());
		Serial.print(" ");
		
		hours = RTC.getHours();
		minutes = RTC.getMinutes(); 
		seconds = RTC.getSeconds();
		
		if(hours<10)
			Serial.print("0");
        Serial.print(hours);
        Serial.print(":");
		if(minutes<10)
			Serial.print("0");
        Serial.print(minutes);
        Serial.print(":");
		if(seconds<10)
			Serial.print("0");
        Serial.print(RTC.getSeconds());
        Serial.print("");
        if (RTC.getHourMode() == CLOCK_H12)
        {
            switch (RTC.getMeridiem())
            {
                case HOUR_AM:
                    Serial.print(" AM");
                    break;
                case HOUR_PM:
                    Serial.print(" PM");
                    break;
            }   
        }
        Serial.println();
        delay(1000);
    }       
    else
    {
        delay(250);

        Serial.println("No");
        Serial.println("Setting Time");
       // RTC.setHourMode(CLOCK_H12); //Comment if RTC PCF8563
       // RTC.setHourMode(CLOCK_H24);  
        RTC.setDateTime(__DATE__, __TIME__);
        RTC.updateWeek();           //Update Weekdaybased on new date.    
        Serial.println("New Time Set");
        Serial.print(__DATE__);
        Serial.print(" ");
        Serial.println(__TIME__);
        RTC.startClock(); //Start the Clock;
    }

}

void loop() {
  sd();
  LCD();
 connect_esp2();
 connect_esp3();
 send_temp_to_esp3();
 controlValve();
 server.handleClient();
  
}



