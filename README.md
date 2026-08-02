# CASE — Compact Ambient Sensing Environment

An ESP32-based indoor environment monitor. It reads temperature and humidity, derives dew point and trends, keeps its own history, logs locally and to the cloud, and serves a live web dashboard — with a reliability layer that tracks its own uptime, reconnects, and failures.

Started as a basic "show the temperature on a screen" weather station and grew into a proper monitoring system. Currently a mains/battery desktop build; evolving into a keychain-sized portable version on an ESP32-C3.

## Features

**Sensing & data**
- Temperature and humidity via DHT11
- Derived dew point
- Rolling averages and min/max tracking
- Trend detection (rising / falling / steady)

**Display**
- 4-screen auto-cycling OLED: status, temperature graph, humidity graph, statistics
- On-device history graphs drawn from a circular buffer

**Web dashboard**
- Self-hosted responsive dashboard (station + AP mode)
- Live updates without page refresh, fed by a JSON API (`/data`)
- Downloadable CSV log (`/download`)

**Cloud**
- Firebase Realtime Database upload of current and historical readings
- Anonymous auth with automatic token refresh

**Reliability**
- Automatic WiFi and Firebase reconnection
- Counters for upload success/failure, sensor errors, WiFi reconnects, and uptime
- Designed to run unattended and report its own failure modes

**Power**
- Battery powered via a TP4056 charger with battery protection

## Hardware

| Part | Role |
|------|------|
| ESP32 (DevKit V1) | Microcontroller + WiFi |
| DHT11 | Temperature + humidity sensor |
| 0.96" SSD1306 OLED (I²C) | On-device display |
| TP4056 (protected) | LiPo charging + battery protection |
| LiPo cell | Battery power |

**OLED wiring (I²C):** VCC → 3V3, GND → GND, SCL → GPIO22, SDA → GPIO21

## Project structure

This is a multi-file Arduino sketch. Open `WeatherStation.ino` in the Arduino IDE — it compiles all tabs together.

| File | Purpose |
|------|---------|
| `WeatherStation.ino` | Libraries, globals, config, setup, main loop |
| `Helpers.ino` | Formatting, history maths, dew point, trends |
| `WifiTime.ino` | WiFi connection and NTP time sync |
| `Firebase.ino` | Firebase anonymous sign-in |
| `FirebaseDatabase.ino` | Firebase database uploads |
| `HistoryLogging.ino` | SPIFFS CSV logging and history storage |
| `Sensor.ino` | Sensor reading |
| `WebServerPage.ino` | Dashboard routes and HTML page |
| `DisplayScreens.ino` | OLED screens and graph drawing |

## Setup

1. Install the ESP32 board package in the Arduino IDE (Boards Manager → "esp32" by Espressif).
2. Select **ESP32 Dev Module** as the board.
3. Open `WeatherStation.ino` and fill in your WiFi and Firebase details at the top (see Configuration below).
4. Upload the sketch.
5. Open the Serial Monitor at **115200 baud** to see the assigned IP address, then open that IP in a browser on the same network.

## Configuration

Fill these in at the top of `WeatherStation.ino` before uploading:

```cpp
// ===== WiFi =====
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";

// ===== Firebase =====
const char* FIREBASE_HOST = "";
const char* FIREBASE_API_KEY = "";
```

These are left blank in the repo on purpose — add your own values locally and don't commit them. Also make sure your Firebase Realtime Database **rules** are not left open to public read/write.

## Roadmap

Moving from a fixed desktop unit to a portable, keychain-sized build:

- ESP32-C3 SuperMini (smaller, lower power)
- 1.28" round colour display (GC9A01)
- BME280 sensor (adds barometric pressure)
- Custom PCB
- On-demand WiFi + deep sleep for multi-week battery life
- Optional true NDIR CO₂ sensing (SCD41)

## License

MIT
