/*
 * potentiometer.ino — ANU Electronics IoT Smart Starter Kit
 * Component 07 — 10k Potentiometer Analog Input
 *
 * Wiring:
 *   Pot left leg → GND
 *   Pot middle (wiper) → GPIO 34 (ADC)
 *   Pot right leg → 3.3V
 *   LED via 220Ω → GPIO 4 (brightness controlled by pot)
 */

#define POT_PIN 34
#define LED_PIN 4

void setup() {
  Serial.begin(115200);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(LED_PIN, 0);
}

void loop() {
  int raw        = analogRead(POT_PIN);
  float voltage  = (raw / 4095.0) * 3.3;
  int brightness = map(raw, 0, 4095, 0, 255);
  ledcWrite(0, brightness);
  Serial.printf("ADC: %d  Voltage: %.2fV  Brightness: %d%%\n",
                raw, voltage, (brightness * 100) / 255);
  delay(100);
}
