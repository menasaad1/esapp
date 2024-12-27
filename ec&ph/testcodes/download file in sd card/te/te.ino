#include <WiFi.h>
#include <WebServer.h>
#include <SD.h>
#include <SPI.h>

// SD card settings
#define SD_CS_PIN 15  // CS Pin
#define SD_MOSI 23    // MOSI Pin
#define SD_MISO 19    // MISO Pin
#define SD_SCK 18     // SCK Pin

// Web server instance
WebServer server(80);

// Access Point credentials
const char* ap_ssid = "ESP32-AccessPoint";
const char* ap_password = "12345678"; // At least 8 characters

void setup() {
    Serial.begin(115200);

    // Start the Access Point
    WiFi.softAP(ap_ssid, ap_password);
    Serial.println("Access Point started.");
    Serial.print("Connect to Wi-Fi network: ");
    Serial.println(ap_ssid);
    Serial.print("Access Point IP address: ");
    Serial.println(WiFi.softAPIP());

    // Initialize custom SPI for SD card
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS_PIN);
    if (!SD.begin(SD_CS_PIN)) {
        Serial.println("SD card initialization failed!");
        return;
    }
    Serial.println("SD card initialized.");

    // Set up web server routes
    server.on("/", HTTP_GET, listFiles);  // List all files and folders
    server.on("/download", HTTP_GET, handleFileDownload);  // Download a specific file

    server.begin();
    Serial.println("Web server started.");
}

void loop() {
    server.handleClient();
}

// Function to list all files and folders in the SD card
void listFiles() {
    String html = R"rawliteral(
        <!DOCTYPE html>
        <html lang="en">
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>ESP32 File Browser</title>
            <style>
                body {
                    font-family: Arial, sans-serif;
                    margin: 0;
                    padding: 0;
                    background-color: #f4f4f4;
                }
                header {
                    background: #0078D7;
                    color: #fff;
                    text-align: center;
                    padding: 10px 0;
                }
                .container {
                    max-width: 800px;
                    margin: 20px auto;
                    padding: 20px;
                    background: #fff;
                    border-radius: 8px;
                    box-shadow: 0 2px 5px rgba(0, 0, 0, 0.1);
                }
                h1 {
                    font-size: 1.5rem;
                    margin-bottom: 20px;
                }
                ul {
                    list-style: none;
                    padding: 0;
                }
                li {
                    padding: 10px;
                    margin: 5px 0;
                    background: #f9f9f9;
                    border: 1px solid #ddd;
                    border-radius: 4px;
                }
                a {
                    text-decoration: none;
                    color: #0078D7;
                }
                a:hover {
                    text-decoration: underline;
                }
                input[type="checkbox"] {
                    margin-right: 10px;
                }
                .button {
                    padding: 10px;
                    background-color: #0078D7;
                    color: white;
                    border: none;
                    border-radius: 5px;
                    cursor: pointer;
                }
                .button:hover {
                    background-color: #005fa3;
                }
            </style>
        </head>
        <body>
            <header>
                <h1>ESP32 File Browser</h1>
            </header>
            <div class="container">
                <h1>Select Files to Download</h1>
                <form action="/download" method="get">
    )rawliteral";

    // Get current directory or root
    String currentDir = "/";
    if (server.hasArg("dir")) {
        currentDir = "/" + server.arg("dir");
    }

    // List files and folders in the current directory
    File root = SD.open(currentDir);
    if (!root) {
        html += "<li>Failed to open directory.</li>";
    } else {
        File file = root.openNextFile();
        while (file) {
            String fileName = file.name();
            if (file.isDirectory()) {
                html += "<li><a href='?dir=" + currentDir + fileName + "/'>" + "[DIR] " + fileName + "</a></li>";
            } else {
                html += "<li><input type='checkbox' name='files' value='" + currentDir + fileName + "'> " + fileName + "</li>";
            }
            file = root.openNextFile();
        }
        root.close();
    }

    html += R"rawliteral(
                <br><br>
                <button type="submit" class="button">Download Selected Files</button>
            </form>
            </div>
        </body>
        </html>
    )rawliteral";

    server.send(200, "text/html", html);
}

// Function to handle file download
void handleFileDownload() {
    if (!server.hasArg("files")) {
        server.send(400, "text/plain", "No files selected.");
        return;
    }

    String selectedFiles = server.arg("files");
    Serial.println("Selected files: " + selectedFiles);

    // Handle file download
    File file = SD.open(selectedFiles);
    if (!file) {
        Serial.println("File not found: " + selectedFiles);
        server.send(404, "text/plain", "File not found.");
        return;
    }

    // Send the file for download
    server.streamFile(file, "text/csv");
    file.close();
}
