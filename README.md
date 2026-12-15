# ESP32 Soil Moisture Monitor (I2C OLED)

A compact plant hydration monitor built with an **ESP32 LOLIN C3 Pico**, a **Capacitive Soil Moisture Sensor v2.0**, and a **128x64 SSD1306 I2C OLED display**, housed in a custom 3D-printed PLA enclosure.

## Display States

| Dry — Needs Watering (< 30%) | Optimal Moisture (30% – 69%) | Too Wet (≥ 70%) |
| :---: | :---: | :---: |
| <img src="dry_display.png" alt="Dry soil 14%" width="190"> | <img src="optimal_display.png" alt="Optimal moisture 48%" width="190"> | <img src="wet_display.png" alt="Too wet 100%" width="190"> |
| **Droplet icon** | **Checkmark icon** | **X icon** |

## Features
- **Noise Filtering:** Averages 20 consecutive ADC samples (10 ms apart) for stable moisture readings
- **OLED Visual Indicators:** Displays real-time percentage alongside custom status icons (droplet, checkmark, or `X`)
- **Serial Telemetry:** Outputs raw ADC values and mapped percentages over Serial (`9600` baud) for easy calibration
- **Simple Calibration:** Configurable `dryValue` and `wetValue` thresholds directly in firmware

## Hardware Components
- 1x ESP32 LOLIN C3 Pico
- 1x Capacitive Soil Moisture Sensor v2.0
- 1x 0.96" I2C OLED Display (SSD1306, 128x64, I2C address `0x3C`)
- 1x Custom 3D-printed PLA enclosure
- Jumper wires & USB cable

## Pinout / Wiring
| Component | Pin | ESP32 LOLIN C3 Pico GPIO |
| :--- | :---: | :---: |
| OLED Display (SSD1306) | VCC | 3.3V |
| OLED Display (SSD1306) | GND | GND |
| OLED Display (SSD1306) | SDA | GPIO 4 |
| OLED Display (SSD1306) | SCL | GPIO 5 |
| Capacitive Moisture Sensor | VCC | 3.3V |
| Capacitive Moisture Sensor | GND | GND |
| Capacitive Moisture Sensor | AOUT (Signal) | GPIO 1 |

## Sensor Calibration
The firmware maps the 12-bit ESP32 ADC reading to `0–100%` using two constants at the top of `soil_moisture_oled.ino`:

- `dryValue = 4095` — raw ADC reading in dry air/soil (`0%`)
- `wetValue = 1200` — raw ADC reading in wet soil/water (`100%`)

To recalibrate for your own sensor and soil:
1. Upload the code and open the **Serial Monitor** at **`9600` baud**.
2. Record the printed `ADC=` value when completely dry (`dryValue`) and when submerged up to the warning line in water (`wetValue`).
3. Update both variables in the code and re-upload.

## How to Use
1. Open `soil_moisture_oled.ino` in **Arduino IDE** (with the ESP32 board package installed).
2. Install the required libraries from **Library Manager**:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
3. Select **LOLIN C3 Pico** and your COM port, then click **Upload**.

## License
Distributed under the MIT License. See `LICENSE` for more information.
