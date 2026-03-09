/*
 * smart_security.ino — ANU Electronics IoT Smart Starter Kit
 * Project 3 — Smart Security System with WiFi Dashboard
 *
 * Wiring:
 *   PIR OUT → GPIO 27 | LED → GPIO 4 | Buzzer → GPIO 19
 *   OLED SCL → GPIO 22 | SDA → GPIO 21
 */

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* pass = "YOUR_WIFI_PASSWORD";

#define PIR_PIN 27
#define LED_PIN 4
#define BUZ_PIN 19

int    alertCount = 0;
bool   armed      = true;
String lastAlert  = "None";

Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>"
    "<meta http-equiv='refresh' content='3'><meta name='viewport' content='width=device-width'>"
    "<style>body{font-family:Arial;background:#0d1b2a;color:#fff;text-align:center;padding:30px}"
    "h1{color:#f97316}.status{font-size:2rem;padding:20px;border-radius:12px;margin:15px}"
    ".armed{background:#dc2626}.safe{background:#16a34a}"
    ".btn{padding:12px 28px;border:none;border-radius:8px;font-size:1rem;cursor:pointer;margin:8px}</style></head>"
    "<body><h1>&#128272; ANU Smart Security</h1>"
    "<div class='status " + String(armed ? "armed" : "safe") + "'>"
    + String(armed ? "🔴 ARMED" : "🟢 DISARMED") + "</div>"
    "<p>Total Alerts: <strong>" + alertCount + "</strong></p>"
    "<p>Last: " + lastAlert + "</p>"
    "<a href='/arm'><button class='btn' style='background:#dc2626;color:white'>ARM</button></a>"
    "<a href='/disarm'><button class='btn' style='background:#16a34a;color:white'>DISARM</button></a>"
    "</body></html>";
  server.send(200, "text/html", html);
}

void triggerAlarm() {
  alertCount++;
  lastAlert = "T=" + String(millis() / 1000) + "s";
  for (int i = 0; i < 10; i++) {
    digitalWrite(LED_PIN, HIGH); digitalWrite(BUZ_PIN, HIGH); delay(100);
    digitalWrite(LED_PIN, LOW);  digitalWrite(BUZ_PIN, LOW);  delay(100);
  }
  display.clearDisplay(); display.setTextSize(2); display.setTextColor(WHITE);
  display.setCursor(15, 20); display.println("ALERT!");
  display.setTextSize(1); display.setCursor(5, 50);
  display.print("Count: "); display.println(alertCount);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT); pinMode(LED_PIN, OUTPUT); pinMode(BUZ_PIN, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());
  server.on("/",        handleRoot);
  server.on("/arm",     []() { armed = true;  handleRoot(); });
  server.on("/disarm",  []() { armed = false; handleRoot(); });
  server.begin();
  Serial.println("PIR warming up 30s..."); delay(30000);
  Serial.println("Security READY");
}

void loop() {
  server.handleClient();
  if (armed && digitalRead(PIR_PIN) == HIGH) { triggerAlarm(); delay(5000); }
}
