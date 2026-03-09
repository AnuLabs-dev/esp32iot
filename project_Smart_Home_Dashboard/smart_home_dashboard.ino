/*
 * smart_home_dashboard.ino — ANU Electronics IoT Smart Starter Kit
 * Project 4 — Complete Smart Home Dashboard (Capstone)
 *
 * Combines ALL sensors and outputs into one live IoT web dashboard.
 * Accessible from any browser on the same WiFi network.
 *
 * Libraries: DHT sensor library (Adafruit), Adafruit SSD1306, Adafruit GFX
 *
 * Wiring:
 *   DHT11  S → GPIO 15      OLED SCL → GPIO 22
 *   LDR   AO → GPIO 34      OLED SDA → GPIO 21
 *   PIR  OUT → GPIO 27      LED      → GPIO 4 via 220Ω
 *   Relay IN → GPIO 23      Buzzer   → GPIO 19
 *
 * Replace ssid and pass with your WiFi credentials.
 * Open Serial Monitor at 115200 baud to find the IP address.
 */

#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* pass = "YOUR_WIFI_PASSWORD";

#define DHT_PIN   15
#define LDR_PIN   34
#define PIR_PIN   27
#define RELAY_PIN 23
#define LED_PIN   4
#define BUZ_PIN   19

DHT dht(DHT_PIN, DHT11);
Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);

float  g_temp   = 0, g_hum = 0;
int    g_light  = 0;
bool   g_motion = false, g_relay = false;

void handleRoot() {
  int lightPct = map(g_light, 0, 4095, 0, 100);
  String html = "<!DOCTYPE html><html><head>"
    "<meta charset='UTF-8'><meta name='viewport' content='width=device-width'>"
    "<meta http-equiv='refresh' content='3'>"
    "<title>ANU Smart Home</title>"
    "<style>"
    "body{font-family:Arial;background:#0d1b2a;color:#fff;margin:0;padding:20px}"
    "h1{text-align:center;color:#f97316;margin-bottom:24px}"
    ".grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(180px,1fr));gap:16px}"
    ".card{background:#1a3a5c;border-radius:14px;padding:20px;text-align:center}"
    ".val{font-size:2.2rem;font-weight:900;color:#f97316}"
    ".label{font-size:0.85rem;color:#aaa;margin-top:6px}"
    ".green{color:#16a34a}.red{color:#dc2626}"
    ".btn{padding:10px 22px;border:none;border-radius:8px;cursor:pointer;font-size:0.95rem;margin-top:10px;color:white}"
    "</style></head><body>"
    "<h1>&#127968; ANU Smart Home Dashboard</h1>"
    "<div class='grid'>"
    "<div class='card'><div class='val'>" + String(g_temp, 1) + " &deg;C</div><div class='label'>&#127777; Temperature</div></div>"
    "<div class='card'><div class='val'>" + String(g_hum, 0) + " %</div><div class='label'>&#128167; Humidity</div></div>"
    "<div class='card'><div class='val'>" + String(lightPct) + " %</div><div class='label'>&#9728; Light Level</div></div>"
    "<div class='card'><div class='val " + String(g_motion ? "red" : "green") + "'>" + String(g_motion ? "YES" : "NO") + "</div><div class='label'>&#128065; Motion</div></div>"
    "<div class='card'><div class='val'>" + String(g_relay ? "ON" : "OFF") + "</div><div class='label'>&#128256; Relay</div>"
    "<br><a href='/relay_on'><button class='btn' style='background:#16a34a'>ON</button></a> "
    "<a href='/relay_off'><button class='btn' style='background:#dc2626'>OFF</button></a></div>"
    "</div>"
    "<p style='text-align:center;color:#555;margin-top:20px'>Auto-refreshes every 3 seconds | "
    "<a href='/' style='color:#f97316'>Refresh now</a></p>"
    "</body></html>";
  server.send(200, "text/html", html);
}

void updateOLED() {
  display.clearDisplay();
  display.setTextSize(1); display.setTextColor(WHITE);
  display.setCursor(0, 0);  display.println("Smart Home Dashboard");
  display.drawLine(0, 9, 128, 9, WHITE);
  display.setCursor(0, 13); display.printf("T: %.1fC  H: %.0f%%", g_temp, g_hum);
  display.setCursor(0, 25); display.printf("Light: %d%%", map(g_light, 0, 4095, 0, 100));
  display.setCursor(0, 37); display.printf("Motion: %s", g_motion ? "YES!" : "No");
  display.setCursor(0, 49); display.printf("Relay: %s", g_relay ? "ON" : "OFF");
  display.display();
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, HIGH); // OFF initially
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZ_PIN, OUTPUT);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nDashboard: http://" + WiFi.localIP().toString());

  server.on("/",           handleRoot);
  server.on("/relay_on",   []() { g_relay = true;  digitalWrite(RELAY_PIN, LOW);  handleRoot(); });
  server.on("/relay_off",  []() { g_relay = false; digitalWrite(RELAY_PIN, HIGH); handleRoot(); });
  server.begin();

  // PIR warmup
  display.clearDisplay(); display.setTextSize(1); display.setTextColor(WHITE);
  display.setCursor(10, 25); display.println("PIR warming up...");
  display.setCursor(20, 40); display.println("Please wait 30s");
  display.display();
  delay(30000);
  Serial.println("System READY");
}

void loop() {
  server.handleClient();

  static unsigned long last = 0;
  if (millis() - last > 2000) {
    last = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) g_temp = t;
    if (!isnan(h)) g_hum  = h;
    g_light  = analogRead(LDR_PIN);
    g_motion = digitalRead(PIR_PIN);

    // Motion LED feedback
    digitalWrite(LED_PIN, g_motion ? HIGH : LOW);

    // High temp alarm
    if (g_temp > 35.0) {
      digitalWrite(BUZ_PIN, HIGH); delay(100); digitalWrite(BUZ_PIN, LOW);
    }

    updateOLED();
    Serial.printf("T:%.1f H:%.0f Light:%d Motion:%d\n",
                  g_temp, g_hum, g_light, g_motion);
  }
}
