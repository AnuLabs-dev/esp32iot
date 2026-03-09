/*
 * ir_counter.ino — ANU Electronics IoT Smart Starter Kit
 * Component 10 — IR Sensor Object Detection & Counter
 *
 * Wiring:
 *   IR OUT → GPIO 13 (LOW = object detected)
 *   IR VCC → 3.3V | IR GND → GND
 *   LED via 220Ω → GPIO 4 | Buzzer → GPIO 19
 */

#define IR_PIN  13
#define LED_PIN 4
#define BUZ_PIN 19

int  count     = 0;
bool lastState = true;

void setup() {
  Serial.begin(115200);
  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZ_PIN, OUTPUT);
}

void loop() {
  bool current = digitalRead(IR_PIN);
  if (lastState == true && current == false) { // Falling edge
    count++;
    Serial.printf("Object detected! Count: %d\n", count);
    digitalWrite(LED_PIN, HIGH); digitalWrite(BUZ_PIN, HIGH); delay(100);
    digitalWrite(LED_PIN, LOW);  digitalWrite(BUZ_PIN, LOW);
  }
  lastState = current;
  delay(10);
}
