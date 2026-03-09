# IoT Smart Starter Kit — ANU Electronics

> **Build real IoT projects with the ESP32 — from first LED blink to cloud-connected Smart Home Dashboard**

[![ESP32](https://img.shields.io/badge/MCU-ESP32-orange)](https://www.espressif.com/en/products/socs/esp32)
[![WiFi](https://img.shields.io/badge/WiFi-802.11%20b%2Fg%2Fn-blue)](https://www.espressif.com)
[![IDE](https://img.shields.io/badge/IDE-Arduino%202.x-teal)](https://www.arduino.cc/en/software)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)]()
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

---

## 📦 What's in the Kit

| Component | Qty | Component | Qty |
|-----------|-----|-----------|-----|
| ESP32 Dev Board | 1 | DHT11 Module | 1 |
| OLED 128×64 Display | 1 | LDR Module | 1 |
| PIR Motion Sensor | 1 | IR Sensor | 1 |
| Relay Module | 1 | Buzzer Module | 1 |
| 10k Potentiometer | 1 | Push Button | 1 |
| Red LED | 1 | Green LED | 1 |
| Yellow LED | 1 | RGB LED | 1 |
| 220Ω Resistors | 5 | 330Ω Resistors | 5 |
| 1kΩ Resistors | 5 | 10kΩ Resistors | 5 |
| F-M Jumpers | 20 | M-M Jumpers | 20 |
| F-F Jumpers | 10 | Breadboard | 1 |
| USB Programming Cable | 1 | Resistor Colour Card | 1 |

---

## 🗂️ Repository Structure

```
anu-iot-smart-kit/
├── 01_LED_Blink/                   led_blink.ino
├── 02_RGB_LED/                     rgb_led.ino
├── 03_Buzzer/                      buzzer_tones.ino
├── 04_Relay_Module/                relay_control.ino
├── 05_OLED_Display/                oled_dashboard.ino
├── 06_Push_Button/                 button_toggle.ino
├── 07_Potentiometer/               potentiometer.ino
├── 08_DHT11_Sensor/                dht11_read.ino
├── 09_LDR_Light_Sensor/            ldr_autolight.ino
├── 10_IR_Sensor/                   ir_counter.ino
├── 11_PIR_Motion/                  pir_alarm.ino
├── project_WiFi_LED_Control/       wifi_led_control.ino
├── project_IoT_Weather_Monitor/    iot_weather.ino
├── project_Smart_Security/         smart_security.ino
├── project_Smart_Home_Dashboard/   smart_home_dashboard.ino
├── docs/
│   └── iot_smart_starter_kit_tutorial.html
├── README.md
├── GETTING_STARTED.md
└── LICENSE
```

---

## ⚡ Quick Start

### Requirements

| Tool | Download |
|------|----------|
| Arduino IDE 2 | [arduino.cc/en/software](https://www.arduino.cc/en/software) |
| ESP32 Board Package | Added via Boards Manager (see GETTING_STARTED.md) |
| Libraries | DHT (Adafruit), Adafruit SSD1306, Adafruit GFX |

### First Upload (3 steps)

1. Install Arduino IDE 2 + ESP32 board package (see GETTING_STARTED.md)
2. Open any `.ino` file → select **ESP32 Dev Module** board + your COM port
3. Click **Upload (→)** — code flashes in seconds

---

## 📌 Pin Reference

| Component | Signal Pin | Power | Notes |
|-----------|-----------|-------|-------|
| Red LED | GPIO 4 | — | via 220Ω resistor |
| Green LED | GPIO 5 | — | via 220Ω resistor |
| Yellow LED | GPIO 18 | — | via 220Ω resistor |
| RGB LED R/G/B | GPIO 25/26/27 | — | via 220Ω each, common cathode → GND |
| Buzzer | GPIO 19 | VIN/5V | Passive buzzer, PWM driven |
| Relay IN | GPIO 23 | VIN/5V | Active LOW (LOW = relay ON) |
| OLED SCL/SDA | GPIO 22/21 | 3.3V | I2C address 0x3C |
| Push Button | GPIO 15 | — | INPUT_PULLUP (LOW when pressed) |
| Potentiometer | GPIO 34 (ADC) | 3.3V | Middle leg to ADC |
| DHT11 Data | GPIO 15 | 3.3V | Module has built-in pull-up |
| LDR AO/DO | GPIO 34 / GPIO 35 | 3.3V | AO=analog, DO=digital threshold |
| IR Sensor OUT | GPIO 13 | 3.3V | LOW = object detected |
| PIR Motion OUT | GPIO 27 | 3.3V | HIGH = motion, 30s warmup |

---

## 📚 Component Sketches

| # | Sketch | What You Learn |
|---|--------|---------------|
| 01 | LED Blink | GPIO output, `digitalWrite()`, traffic light logic |
| 02 | RGB LED | PWM mixing, `ledcSetup()`, colour theory |
| 03 | Buzzer | PWM tones, `ledcWriteTone()`, musical notes |
| 04 | Relay | Active LOW control, mains safety principles |
| 05 | OLED Display | I2C, SSD1306 library, text & graphics rendering |
| 06 | Push Button | `INPUT_PULLUP`, debounce with `millis()` |
| 07 | Potentiometer | 12-bit ADC (`analogRead()`), PWM brightness |
| 08 | DHT11 | Single-wire sensor, library usage, heat index |
| 09 | LDR | Analog + digital sensor, auto night light |
| 10 | IR Sensor | Object detection, edge detection, counter |
| 11 | PIR Motion | PIR timing, interrupt-style polling |

---

## 🏠 IoT Projects

| # | Project | Components | Highlights |
|---|---------|-----------|------------|
| P1 | WiFi LED Control | LED, ESP32 WiFi | Web server, mobile control |
| P2 | IoT Weather Monitor | DHT11, OLED, WiFi | Live web dashboard, auto-refresh |
| P3 | Smart Security System | PIR, LED, Buzzer, OLED, WiFi | ARM/DISARM from phone, alert counter |
| P4 | Smart Home Dashboard | ALL sensors + relay | Complete IoT system, relay control from browser |

---

## 📖 Tutorial

The full interactive tutorial is in `docs/iot_smart_starter_kit_tutorial.html`.
Open it in any browser — no internet required.

---

## 🏢 About ANU Electronics

**ANU Electronics** · [AnuElectronics.com](https://anuelectronics.com)
4/257 Bajanai Koil Street, Sholavaram, Chennai 600067
📞 +91 93454 49314

*Professional electronics kits for students, makers, and engineers.*

---

## 📄 License

MIT License — see [LICENSE](LICENSE) for details.
