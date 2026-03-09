/*
 * button_toggle.ino — ANU Electronics IoT Smart Starter Kit
 * Component 06 — Push Button Digital Input with Debounce
 *
 * Wiring:
 *   Button one side → GPIO 15 (INPUT_PULLUP)
 *   Button other side → GND
 *   LED anode via 220Ω → GPIO 4
 */

#define BTN_PIN  15
#define LED_PIN  4

bool ledState = false;
unsigned long lastPress = 0;

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  if (digitalRead(BTN_PIN) == LOW) {
    unsigned long now = millis();
    if (now - lastPress > 200) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      Serial.println(ledState ? "LED ON" : "LED OFF");
      lastPress = now;
    }
  }
}
