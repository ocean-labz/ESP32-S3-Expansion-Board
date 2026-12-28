# ESP32-S3 Expansion Board — Hardware Guide

<p align="left">
  <a href="https://oceanlabz.com">
    <img src="../assets/oceanlabz-logo/oceanlabz-logo.svg" alt="OceanLabz Logo" height="48">
  </a>
</p>

**Official Hardware Reference** — *Explore. Build. Innovate.*  
Website: [https://oceanlabz.com](https://oceanlabz.com) | Copyright © 2026 OceanLabz. All Rights Reserved.

---

## 1. Power Rails Overview

| Rail | Used By | Notes |
|---|---|---|
| `3.3V` | INMP441 `VDD`, ST7735 TFT `VCC`, SSD1306 OLED `VCC`* | Do **not** feed `5V` to INMP441 or ST7735 logic pins. *Verify your OLED module's voltage rating. |
| `5V` | MAX98357A `VIN` | Required for speaker amplifier output stage. |
| `GND` | All modules, INMP441 `L/R`, MAX98357A `GAIN` | Must be common across all connected peripherals. |
| Onboard | OV2640 Camera | Exact onboard power/GND rail routing: **Not verified** |

---

## 2. Master GPIO Allocation Matrix

| GPIO | Assigned Signal(s) | Tests | Special Hardware Notes |
|---|---|---|---|
| `GPIO0` | `BOOT` Button | 01 | Onboard active-LOW push button (`INPUT_PULLUP`) |
| `GPIO1` | INMP441 `WS` | 01 | I2S0 word select (`LRCLK`) |
| `GPIO2` | INMP441 `SCK` | 01 | I2S0 serial bit clock |
| `GPIO3` | ST7735 `CS` | 01, 02, 03 | ESP32-S3 strapping pin |
| `GPIO4` | OV2640 `SIOD` | 03 | Camera SCCB data (`SDA`) |
| `GPIO5` | OV2640 `SIOC` | 03 | Camera SCCB clock (`SCL`) |
| `GPIO6` | OV2640 `VSYNC` | 03 | Camera vertical sync |
| `GPIO7` | OV2640 `HREF` | 03 | Camera horizontal reference |
| `GPIO8` | OV2640 `D2 / Y4` | 03 | Camera parallel data bit 2 |
| `GPIO9` | OV2640 `D1 / Y3` | 03 | Camera parallel data bit 1 |
| `GPIO10` | OV2640 `D3 / Y5` | 03 | Camera parallel data bit 3 |
| `GPIO11` | OV2640 `D0 / Y2` | 03 | Camera parallel data bit 0 |
| `GPIO12` | OV2640 `D4 / Y6` | 03 | Camera parallel data bit 4 |
| `GPIO13` | OV2640 `PCLK` | 03 | Camera pixel clock |
| `GPIO14` | MAX98357A `BCLK` | 01 | I2S1 bit clock |
| `GPIO15` | OV2640 `XCLK` | 03 | 20 MHz master clock (`LEDC_CHANNEL_0`) |
| `GPIO16` | OV2640 `D7 / Y9` | 03 | Camera parallel data bit 7 |
| `GPIO17` | OV2640 `D6 / Y8` | 03 | Camera parallel data bit 6 |
| `GPIO18` | OV2640 `D5 / Y7` | 03 | Camera parallel data bit 5 |
| `GPIO19` | ST7735 `BL` | 01, 02, 03 | Backlight control; also ESP32-S3 native USB `D−` |
| `GPIO20` | ST7735 `RST` | 01, 02, 03 | Display reset; also ESP32-S3 native USB `D+` |
| `GPIO21` | ST7735 `DIN` / SSD1306 `SDA` | 01–03 / 04 | **Shared pin — use one display at a time** |
| `GPIO41` | MAX98357A `DIN` | 01 | I2S1 digital audio data in |
| `GPIO42` | INMP441 `SD` | 01 | I2S0 serial audio data out |
| `GPIO45` | ST7735 `CLK` / SSD1306 `SCL` | 01–03 / 04 | **Shared pin**; ESP32-S3 strapping pin |
| `GPIO46` | MAX98357A `LRC` | 01 | I2S1 left/right clock; ESP32-S3 strapping pin |
| `GPIO47` | ST7735 `D/C` | 01, 02, 03 | Display data/command select |

---

## 3. Practical Integration Notes

1. **Shared Display Pins (`GPIO21` & `GPIO45`):**
   - Tests 01, 02, and 03 use `GPIO21`/`GPIO45` for the **ST7735 SPI TFT** (`MOSI`/`SCLK`).
   - Test 04 uses `GPIO21`/`GPIO45` for the **SSD1306 I2C OLED** (`SDA`/`SCL`).
   - Do not connect both displays simultaneously unless your hardware isolates them.
2. **ESP32-S3 Strapping Pins (`GPIO3`, `GPIO45`, `GPIO46`):**
   - Avoid adding strong external pull resistors that could interfere with normal boot mode.
3. **Native USB Pins (`GPIO19`, `GPIO20`):**
   - Because the TFT backlight and reset use `GPIO19`/`GPIO20`, use a dedicated USB-UART bridge port for flashing/serial if your board provides one, or disconnect the TFT if native USB fails during upload.
4. **PSRAM Usage:**
   - Enable **`Tools → PSRAM → OPI PSRAM`** in Arduino IDE for **Test 01** (10 s recording buffer instead of 3 s) and **Test 03** (double-buffered camera frames). Exact installed PSRAM capacity: **Not verified**.

---

*Built and documented by **OceanLabz** — Explore. Build. Innovate.*  
*Discover more ESP32 projects, tutorials, and electronics resources at [https://oceanlabz.com](https://oceanlabz.com).*

© 2026 OceanLabz. All Rights Reserved.
