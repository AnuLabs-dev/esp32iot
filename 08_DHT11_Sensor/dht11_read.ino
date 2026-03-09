/*
 * dht11_read.ino — ANU Electronics IoT Smart Starter Kit
 * Component 08 — DHT11 Temperature & Humidity Sensor
 *
 * Library: DHT sensor library by Adafruit
 *
 * Wiring (3-pin module):
 *   S (Data) → GPIO 15 | VCC → 3.3V | GND → GND
 *
 * Module has built-in pull-up — no external resistor needed.
 * Read no faster than once every 2 seconds.
 */

#include "DHT.h"

#define DHT_PIN  15
DHT dht(DHT_PIN, DHT11);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("DHT11 Ready");
}

void loop() {
  delay(2000);
  float hum   = dht.readHumidity();
  float tempC = dht.readTemperature();
  float tempF = dht.readTemperature(true);
  float hi    = dht.computeHeatIndex(tempC, hum, false);

  if (isnan(hum) || isnan(tempC)) {
    Serial.println("DHT11 read failed — check wiring!"); return;
  }
  Serial.printf("Temp: %.1fC / %.1fF  Hum: %.0f%%  HeatIdx: %.1fC\n",
                tempC, tempF, hum, hi);
}
