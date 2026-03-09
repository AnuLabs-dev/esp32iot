/*
 * ldr_autolight.ino — ANU Electronics IoT Smart Starter Kit
 * Component 09 — LDR Light Sensor Auto Night Light
 *
 * Wiring:
 *   LDR AO (Analog) → GPIO 34 | LDR DO (Digital) → GPIO 35
 *   LDR VCC → 3.3V | LDR GND → GND
 *   LED anode via 220Ω → GPIO 4
 *
 * Adjust onboard potentiometer on LDR module to set threshold.
 */

#define LDR_AO  34
#define LDR_DO  35
#define LED_PIN 4

void setup() {
  Serial.begin(115200);
  pinMode(LDR_DO, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int  val     = analogRead(LDR_AO);
  bool isLight = digitalRead(LDR_DO);
  int  pct     = map(val, 0, 4095, 0, 100);

  digitalWrite(LED_PIN, !isLight); // Auto night light: ON when dark

  Serial.printf("Light: %d%%  Status: %s\n", pct, isLight ? "BRIGHT" : "DARK");
  delay(500);
}
