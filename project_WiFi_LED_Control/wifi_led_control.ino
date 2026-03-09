/*
 * wifi_led_control.ino — ANU Electronics IoT Smart Starter Kit
 * Project 1 — WiFi Web Server LED Control
 *
 * Control an LED from any browser on your WiFi network.
 * Upload, open Serial Monitor, find the IP, open it in browser.
 *
 * Wiring: LED via 220Ω → GPIO 4
 * Replace WIFI_SSID and WIFI_PASS with your credentials.
 */

#include <WiFi.h>
#include <WebServer.h>

const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

#define LED_PIN 4
bool ledState = false;

WebServer server(80);

void handleRoot() {
  String html = "<!DOCTYPE html><html>"
    "<head><meta name='viewport' content='width=device-width'>"
    "<title>ANU IoT LED</title>"
    "<style>body{font-family:Arial;text-align:center;background:#0d1b2a;color:#fff;padding:40px}"
    "h1{color:#f97316}.btn{padding:18px 40px;font-size:1.2rem;border:none;border-radius:12px;"
    "cursor:pointer;margin:10px}.on{background:#16a34a;color:#fff}.off{background:#dc2626;color:#fff}</style></head>"
    "<body><h1>&#128161; ANU IoT LED Control</h1>"
    "<p>LED is <strong>" + String(ledState ? "ON" : "OFF") + "</strong></p>"
    "<a href='/on'><button class='btn on'>Turn ON</button></a>"
    "<a href='/off'><button class='btn off'>Turn OFF</button></a>"
    "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());
  server.on("/",    handleRoot);
  server.on("/on",  []() { ledState = true;  digitalWrite(LED_PIN, HIGH); handleRoot(); });
  server.on("/off", []() { ledState = false; digitalWrite(LED_PIN, LOW);  handleRoot(); });
  server.begin();
}

void loop() { server.handleClient(); }
