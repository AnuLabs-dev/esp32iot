/*
 * oled_dashboard.ino — ANU Electronics IoT Smart Starter Kit
 * Component 05 — 128x64 OLED Display (SSD1306, I2C)
 *
 * Libraries: Adafruit SSD1306 + Adafruit GFX Library
 *
 * Wiring:
 *   OLED VCC → 3.3V | GND → GND
 *   OLED SCL → GPIO 22 | SDA → GPIO 21
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!"); while(1);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(15, 20); display.println("ANU Electronics");
  display.setCursor(22, 38); display.println("IoT Smart Kit");
  display.display(); delay(2000);
}

void loop() {
  float temp = 28.5; float hum = 65.0; // Replace with real DHT11 read
  display.clearDisplay();
  display.setTextSize(1); display.setCursor(8, 0); display.println("AnuElectronics IoT");
  display.drawLine(0, 10, 128, 10, WHITE);
  display.setTextSize(2); display.setCursor(0, 16);
  display.print(temp, 1); display.println(" C");
  display.setTextSize(1); display.setCursor(0, 42);
  display.print("Humidity: "); display.print(hum, 0); display.println("%");
  display.display(); delay(1000);
}
