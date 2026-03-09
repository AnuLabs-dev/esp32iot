/*
 * iot_weather.ino — ANU Electronics IoT Smart Starter Kit
 * Project 2 — IoT Weather Monitor with OLED + WiFi Dashboard
 *
 * Libraries: DHT sensor library (Adafruit), Adafruit SSD1306, Adafruit GFX
 *
 * Wiring:
 *   DHT11 S → GPIO 15 | VCC → 3.3V | GND → GND
 *   OLED SCL → GPIO 22 | SDA → GPIO 21 | VCC → 3.3V | GND → GND
 */

#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* pass = "YOUR_WIFI_PASSWORD";

DHT dht(15, DHT11);
Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);

float g_temp = 0, g_hum = 0;

void handleRoot() {
  String page =
    "<!DOCTYPE html><html><head><meta charset='UTF-8'>"
    "<meta http-equiv='refresh' content='5'>"
    "<meta name='viewport' content='width=device-width'>"
    "<title>ANU Weather</title>"
    "<style>body{font-family:Arial;background:#0d1b2a;color:#fff;text-align:center;padding:30px}"
    "h1{color:#f97316}.card{display:inline-block;background:#1a3a5c;border-radius:16px;padding:30px 50px;margin:15px}"
    ".val{font-size:3rem;font-weight:900;color:#f97316}.lbl{font-size:1rem;color:#aaa;margin-top:8px}</style></head>"
    "<body><h1>&#127780; ANU IoT Weather Monitor</h1>"
    "<div class='card'><div class='val'>" + String(g_temp, 1) + " &deg;C</div><div class='lbl'>Temperature</div></div>"
    "<div class='card'><div class='val'>" + String(g_hum, 0) + " %</div><div class='lbl'>Humidity</div></div>"
    "<p style='color:#555;margin-top:20px'>Auto-refreshes every 5 seconds</p></body></html>";
  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());
  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
  static unsigned long last = 0;
  if (millis() - last > 2000) {
    last = millis();
    g_temp = dht.readTemperature();
    g_hum  = dht.readHumidity();
    display.clearDisplay(); display.setTextSize(1); display.setTextColor(WHITE);
    display.setCursor(5, 0);  display.println("ANU IoT Weather");
    display.drawLine(0, 10, 128, 10, WHITE);
    display.setTextSize(2);
    display.setCursor(0, 16); display.print(g_temp, 1); display.println(" C");
    display.setCursor(0, 40); display.print(g_hum, 0);  display.println(" %");
    display.display();
  }
}
