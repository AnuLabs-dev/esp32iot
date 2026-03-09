/*
 * relay_control.ino — ANU Electronics IoT Smart Starter Kit
 * Component 04 — Relay Module Control
 *
 * Wiring:
 *   Relay VCC → VIN/5V | GND → GND | IN → GPIO 23
 *   Active LOW module: LOW = relay ON, HIGH = relay OFF
 *
 * WARNING: Only use DC loads for learning. Mains AC wiring must
 * be done by a qualified electrician.
 */

#define RELAY_PIN 23
#define RELAY_ON()  digitalWrite(RELAY_PIN, LOW)
#define RELAY_OFF() digitalWrite(RELAY_PIN, HIGH)

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  RELAY_OFF();
  Serial.begin(115200);
}

void loop() {
  Serial.println("Relay ON"); RELAY_ON();  delay(3000);
  Serial.println("Relay OFF"); RELAY_OFF(); delay(3000);
}
