/*
 * led_blink.ino — ANU Electronics IoT Smart Starter Kit
 * Component 01 — LED GPIO Output & Traffic Light Sequence
 *
 * Wiring:
 *   Red LED    anode → 220Ω → GPIO 4  | cathode → GND
 *   Green LED  anode → 220Ω → GPIO 5  | cathode → GND
 *   Yellow LED anode → 220Ω → GPIO 18 | cathode → GND
 *
 * Always use a 220Ω resistor in series with each LED!
 */

#define LED_RED    4
#define LED_GREEN  5
#define LED_YELLOW 18

void setup() {
  pinMode(LED_RED,    OUTPUT);
  pinMode(LED_GREEN,  OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  Serial.begin(115200);
  Serial.println("Traffic Light Ready");
}

void loop() {
  // Red — Stop
  digitalWrite(LED_RED, HIGH); digitalWrite(LED_GREEN, LOW); digitalWrite(LED_YELLOW, LOW);
  Serial.println("RED"); delay(2000);

  // Yellow — Get ready
  digitalWrite(LED_RED, LOW); digitalWrite(LED_YELLOW, HIGH);
  Serial.println("YELLOW"); delay(1000);

  // Green — Go
  digitalWrite(LED_YELLOW, LOW); digitalWrite(LED_GREEN, HIGH);
  Serial.println("GREEN"); delay(2000);
}
