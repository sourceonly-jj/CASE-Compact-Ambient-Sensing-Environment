// Jasper's Weather Station
// ESP32 + DHT11 + SSD1306 OLED + Firebase Realtime Database (Anonymous Auth)

#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>
#include <Wire.h>
#include <SPIFFS.h>
#include <WebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <math.h>

// ===== OLED =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ===== DHT11 =====
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ===== WiFi =====
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";

// ===== Firebase =====
const char* FIREBASE_HOST = "";
const char* FIREBASE_API_KEY = "";

// ===== Time =====
const char* TIMEZONE = "GMT0BST,M3.5.0/1,M10.5.0/2";

// ===== Web Server =====
WebServer server(80);

// ===== History =====
#define HISTORY_SIZE 60
float tempHistory[HISTORY_SIZE];
float humHistory[HISTORY_SIZE];
int historyIndex = 0;
bool historyFilled = false;

// ===== Current readings =====
float temperature = NAN;
float humidity = NAN;
char timeStr[16] = "--:--:--";

// ===== Derived/system data =====
float avgTemperature = NAN;
float avgHumidity = NAN;
float dewPointC = NAN;

String tempTrend = "Steady";
String humTrend = "Steady";

unsigned long successfulUploads = 0;
unsigned long failedUploads = 0;
unsigned long wifiReconnectCount = 0;
unsigned long sensorErrorCount = 0;
unsigned long lastSuccessfulUploadMillis = 0;
unsigned long lastSuccessfulReadMillis = 0;

// ===== Firebase auth state =====
String firebaseIdToken = "";
String firebaseRefreshToken = "";
String firebaseLocalId = "";
unsigned long firebaseTokenTime = 0;

// ===== Timing =====
unsigned long lastUpload = 0;
unsigned long lastLog = 0;
unsigned long lastSensorRead = 0;
unsigned long lastScreenSwitch = 0;

const unsigned long uploadInterval = 20000;           // 20 s
const unsigned long logInterval = 60000;              // 60 s
const unsigned long sensorInterval = 2000;            // 2 s
const unsigned long screenSwitchInterval = 8000;      // 8 s
const unsigned long authRefreshInterval = 3000000UL;  // 50 min

// ===== Screen mode =====
int screenMode = 0; // 0=main, 1=temp graph, 2=hum graph, 3=stats

// ==========================
// Setup / Loop
// ==========================

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  dht.begin();
  delay(2000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();

  for (int i = 0; i < HISTORY_SIZE; i++) {
    tempHistory[i] = 0;
    humHistory[i] = 0;
  }

  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS mount failed");
  } else {
    if (!SPIFFS.exists("/log.csv")) {
      File file = SPIFFS.open("/log.csv", FILE_WRITE);
      if (file) {
        file.println("DateTime,Temperature,Humidity");
        file.close();
      }
    }
  }

  syncTime();

  if (WiFi.status() == WL_CONNECTED) {
    firebaseAnonymousSignIn();
  }

  setupWebServer();
}

void loop() {
  ensureWiFi();
  server.handleClient();

  unsigned long now = millis();

  if (now - lastSensorRead >= sensorInterval) {
    lastSensorRead = now;
    readSensor();
  }

  if (WiFi.status() == WL_CONNECTED) {
    ensureFirebaseAuth();
  }

  if (now - lastUpload >= uploadInterval) {
    lastUpload = now;
    uploadCurrentToFirebase(temperature, humidity);
    pushHistoryToFirebase(temperature, humidity);
  }

  if (now - lastLog >= logInterval) {
    lastLog = now;
    if (!isnan(temperature) && !isnan(humidity)) {
      logData(temperature, humidity);
    }
  }

  if (now - lastScreenSwitch >= screenSwitchInterval) {
    lastScreenSwitch = now;
    screenMode++;
    if (screenMode > 3) screenMode = 0;
  }

  if (screenMode == 0) drawMainScreen();
  else if (screenMode == 1) drawTempGraphScreen();
  else if (screenMode == 2) drawHumGraphScreen();
  else drawStatsScreen();
}
