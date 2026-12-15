# ESP32 Soil Moisture Monitor (I2C OLED)

A compact plant hydration monitor built with an **ESP32 LOLIN Pico**, an analog soil moisture sensor, and a **128x64 SSD1306 I2C OLED display**.

<!-- Uncomment after uploading a photo to the repository: -->
<!-- <img src="setup.jpg" alt="ESP32 Soil Moisture Monitor" width="500"> -->

## Features
- **Noise Filtering:** Averages 20 consecutive ADC samples (10 ms apart) for stable readings
- **OLED Visual Indicators:** Displays real-time moisture percentage along with custom status icons (droplet, checkmark, and alert `X`)
- **Serial Telemetry:** Outputs raw ADC values and mapped percentages over Serial (`9600` baud) for easy debugging and calibration
- **Simple Calibration:** Configurable `dryValue` and `wetValue` thresholds directly in code

## Hardware Components
- 1x ESP32 LOLIN Pico
- 1x Analog Soil Moisture Sensor
- 1x 0.96" I2C OLED Display (SSD1306, 128x64, I2C address `0x3C`)
- Jumper wires & USB cable

## Pinout / Wiring
| Component | Pin | ESP32 LOLIN Pico GPIO |
| :--- | :---: | :---: |
| OLED Display (SSD1306) | VCC | 3.3V |
| OLED Display (SSD1306) | GND | GND |
| OLED Display (SSD1306) | SDA | GPIO 4 |
| OLED Display (SSD1306) | SCL | GPIO 5 |
| Soil Moisture Sensor | VCC | 3.3V |
| Soil Moisture Sensor | GND | GND |
| Soil Moisture Sensor | AOUT (Signal) | GPIO 1 |

## Sensor Calibration
The firmware maps the 12-bit ESP32 ADC reading to `0–100%` using two constants at the top of `soil_moisture_oled.ino`:

- `dryValue = 4095` — raw ADC reading in dry air/soil (`0%`)
- `wetValue = 1200` — raw ADC reading in wet soil/water (`100%`)

To calibrate for your specific sensor and soil:
1. Upload the code and open the **Serial Monitor** at **`9600` baud**.
2. Record the printed `ADC=` value when the sensor is completely dry (`dryValue`) and when submerged in water (`wetValue` — keep the upper electronics dry).
3. Update both variables in the code and re-upload.

## How to Use
1. Open `soil_moisture_oled.ino` in **Arduino IDE** (with the ESP32 board package installed).
2. Install the required libraries via **Library Manager**:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
   *(Note: `Wire.h` is included with the ESP32 core.)*
3. Select your **LOLIN Pico** board and COM port, then click **Upload**.

## License
Distributed under the MIT License. See `LICENSE` for more information.
## OLED Status Icons
The display updates roughly once per second and shows a status icon alongside the moisture percentage:

| Moisture Level | Icon | Meaning |
| :--- | :--- | :--- |
| Below 30% | Droplet | Soil is dry — plant needs watering |
| 30% – 69% | Checkmark | Optimal soil moisture |
| 70% and above | X | Soil is too wet / overwatered |
