/*
 * buzzer_tones.ino — ANU Electronics IoT Smart Starter Kit
 * Component 03 — Passive Buzzer PWM Tone Generation
 *
 * Wiring:
 *   Buzzer S (Signal) → GPIO 19
 *   Buzzer VCC        → VIN/5V
 *   Buzzer GND        → GND
 */

#define BUZZER_PIN 19
#define BUZZER_CH  3

void playTone(uint32_t freq, int dur) {
  ledcSetup(BUZZER_CH, freq, 8);
  ledcAttachPin(BUZZER_PIN, BUZZER_CH);
  ledcWrite(BUZZER_CH, 128);
  delay(dur);
  ledcWrite(BUZZER_CH, 0);
}

void setup() { Serial.begin(115200); }

void loop() {
  int notes[] = {262, 294, 330, 349, 392, 440, 494, 523}; // C major scale
  for (int i = 0; i < 8; i++) { playTone(notes[i], 300); delay(50); }
  delay(500);
  for (int i = 0; i < 3; i++) { playTone(2000, 150); delay(100); } // Alarm
  delay(1000);
}
