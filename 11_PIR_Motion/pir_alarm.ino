/*
 * pir_alarm.ino — ANU Electronics IoT Smart Starter Kit
 * Component 11 — PIR Motion Sensor Alarm
 *
 * Wiring:
 *   PIR OUT → GPIO 27 (HIGH = motion) | VCC → 3.3V | GND → GND
 *   LED via 220Ω → GPIO 4 | Buzzer → GPIO 19
 *
 * Wait 30 seconds after power-on for PIR warm-up calibration.
 */

#define PIR_PIN 27
#define LED_PIN 4
#define BUZ_PIN 19

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZ_PIN, OUTPUT);
  Serial.println("PIR warming up 30s..."); delay(30000);
  Serial.println("PIR ready!");
}

void loop() {
  if (digitalRead(PIR_PIN) == HIGH) {
    Serial.println("MOTION DETECTED!");
    digitalWrite(LED_PIN, HIGH);
    for (int i = 0; i < 5; i++) {
      digitalWrite(BUZ_PIN, HIGH); delay(150);
      digitalWrite(BUZ_PIN, LOW);  delay(100);
    }
    delay(3000); digitalWrite(LED_PIN, LOW);
  }
  delay(100);
}
