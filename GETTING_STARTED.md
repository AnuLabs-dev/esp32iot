# Getting Started — IoT Smart Starter Kit

## Step 1 — Install Arduino IDE 2

1. Go to [arduino.cc/en/software](https://www.arduino.cc/en/software)
2. Download Arduino IDE 2.x for your OS and run the installer

## Step 2 — Add ESP32 Board Support

1. Open Arduino IDE → **File → Preferences**
2. In *Additional Boards Manager URLs*, paste:
```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```
3. Go to **Tools → Board → Boards Manager** → search `esp32`
4. Install **esp32 by Espressif Systems**

## Step 3 — Install Libraries

Go to **Sketch → Include Library → Manage Libraries**, install:
- `DHT sensor library` by Adafruit
- `Adafruit Unified Sensor` by Adafruit
- `Adafruit SSD1306` by Adafruit
- `Adafruit GFX Library` by Adafruit

## Step 4 — Select Your Board & Port

1. Connect ESP32 via USB
2. **Tools → Board → esp32 → ESP32 Dev Module**
3. **Tools → Port** → select the COM port that appears

## Step 5 — Upload Your First Sketch

1. Open `01_LED_Blink/led_blink.ino`
2. Click **Upload (→)**
3. Open **Tools → Serial Monitor** at **115200 baud**

## Troubleshooting

| Problem | Fix |
|---------|-----|
| No COM port | Install CH340 or CP2102 USB driver |
| Upload fails | Hold BOOT button while clicking Upload |
| Board not listed | Check Boards Manager URL is correct |
| WiFi not connecting | Verify SSID/password, check 2.4GHz not 5GHz |
| OLED blank | Try address 0x3D instead of 0x3C |
| DHT11 NaN | Increase delay to 3000ms; check 3-pin module orientation |
| PIR always HIGH | Wait 30 seconds after power-on for calibration |

## WiFi Project Setup

For all WiFi projects, find this line at the top of the sketch:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* pass = "YOUR_WIFI_PASSWORD";
```
Replace with your actual WiFi credentials. The ESP32 only supports **2.4GHz** networks.

After uploading, open **Serial Monitor at 115200 baud** — the ESP32 will print its IP address. Open that IP in any browser on the same WiFi network.

---
*ANU Electronics · [AnuElectronics.com](https://anuelectronics.com)*
