/*
 * rgb_led.ino — ANU Electronics IoT Smart Starter Kit
 * Component 02 — RGB LED PWM Colour Mixing
 *
 * Wiring (Common Cathode):
 *   R → 220Ω → GPIO 25 | G → 220Ω → GPIO 26
 *   B → 220Ω → GPIO 27 | GND (longest leg) → GND
 */

#define PIN_R 25
#define PIN_G 26
#define PIN_B 27

void setRGB(int r, int g, int b) {
  ledcWrite(0, r); ledcWrite(1, g); ledcWrite(2, b);
}

void setup() {
  ledcSetup(0, 5000, 8); ledcAttachPin(PIN_R, 0);
  ledcSetup(1, 5000, 8); ledcAttachPin(PIN_G, 1);
  ledcSetup(2, 5000, 8); ledcAttachPin(PIN_B, 2);
}

void loop() {
  setRGB(255, 0,   0);   delay(600); // Red
  setRGB(0,   255, 0);   delay(600); // Green
  setRGB(0,   0,   255); delay(600); // Blue
  setRGB(255, 255, 0);   delay(600); // Yellow
  setRGB(0,   255, 255); delay(600); // Cyan
  setRGB(255, 0,   255); delay(600); // Magenta
  setRGB(255, 140, 0);   delay(600); // Orange
  setRGB(255, 255, 255); delay(600); // White
  // Smooth fade Red → Blue
  for (int i = 0; i <= 255; i++) { setRGB(255-i, 0, i); delay(5); }
}
