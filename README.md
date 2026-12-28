<p align="center">
  <a href="https://oceanlabz.com">
    <img src="assets/branding/oceanlabz-banner.svg" alt="OceanLabz ESP32-S3 Expansion Board" width="100%">
  </a>
</p>

<p align="center">
  <a href="https://oceanlabz.com">
    <img src="assets/oceanlabz-logo/oceanlabz-logo.svg" alt="OceanLabz Logo" height="52">
  </a>
</p>

<h1 align="center">ESP32-S3 Expansion Board</h1>

<p align="center">
  <strong>Explore. Build. Innovate.</strong><br>
  Official Hardware Test Suite &amp; Technical Documentation by <a href="https://oceanlabz.com"><strong>OceanLabz</strong></a>
</p>

<p align="center">
  <a href="https://oceanlabz.com">Website</a> •
  <a href="#test-index">Hardware Tests</a> •
  <a href="docs/hardware-guide.md">Hardware Guide</a> •
  <a href="LICENSE">License</a> •
  <a href="NOTICE">Notice</a>
</p>

---

> **Documentation Accuracy Note:** Every GPIO assignment, library, resolution, and behavior below was extracted directly from the active `.ino` source files in this repository. Any detail not directly verifiable from code or board schematics (such as exact flash size, installed PSRAM size, speaker rating, camera power rails, or physical test sign-off for this session) is explicitly marked **Not verified**.

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Hardware Specifications](#2-hardware-specifications)
3. [Supported Peripherals & Components](#3-supported-peripherals--components)
4. [Required Software & Arduino Libraries](#4-required-software--arduino-libraries)
5. [Installation & Arduino IDE Setup](#5-installation--arduino-ide-setup)
6. [Repository Directory Structure](#6-repository-directory-structure)
7. [Test Index](#test-index)
8. [Individual Test Documentation](#8-individual-test-documentation)
   - [Test 01 — Voice Recorder (INMP441 + MAX98357A + ST7735 TFT)](#test-01--voice-recorder-inmp441--max98357a--st7735-tft)
   - [Test 02 — 1.8" ST7735 SPI TFT Display Test](#test-02--18-st7735-spi-tft-display-test)
   - [Test 03 — Live OV2640 Camera Preview on 1.8" TFT](#test-03--live-ov2640-camera-preview-on-18-tft)
   - [Test 04 — I2C SSD1306 OLED Display Test (128×64)](#test-04--i2c-ssd1306-oled-display-test-128x64)
9. [Board Pinout & Shared GPIO Notes](#9-board-pinout--shared-gpio-notes)
10. [Backup & Archived Files](#10-backup--archived-files)
11. [General Troubleshooting](#11-general-troubleshooting)
12. [Copyright, License & Permissions](#12-copyright-license--permissions)

---

## 1. Project Overview

This is the official **OceanLabz** documentation and hardware test repository for the **ESP32-S3 Expansion Board**. It provides simple, standalone Arduino IDE sketches to verify each peripheral individually and in combination:

- **Audio Recording & Playback:** Record-first, play-after voice recorder combining an **INMP441** I2S microphone, **MAX98357A** I2S amplifier with speaker, onboard `BOOT` button (`GPIO0`), and **1.8" ST7735 TFT** status display.
- **Color SPI Display:** Standalone **1.8" ST7735** (`160 × 128` landscape) graphics and color-cycle test.
- **Live Camera Preview:** **OV2640** parallel DVP camera capturing direct `RGB565` `QQVGA` (`160 × 120`) frames and displaying them live on the ST7735 TFT.
- **Monochrome I2C Display:** Standalone **SSD1306** (`128 × 64`, I2C address `0x3C`) OLED text and counter demo.

For a consolidated power-rail and GPIO matrix, see the [OceanLabz Hardware Guide](docs/hardware-guide.md).

---

## 2. Hardware Specifications

| Parameter | Specification | Status |
|---|---|---|
| Microcontroller | ESP32-S3 | Verified (board target) |
| Flash Size | Board-dependent (commonly 8 MB / 16 MB) | **Not verified** |
| PSRAM | Supported & recommended (`OPI PSRAM` used in Tests 01 & 03; DRAM fallback present) | Code verified; exact capacity **Not verified** |
| Audio Input | INMP441 digital I2S microphone (`I2S_NUM_0`, 16 kHz, 32-bit frame → 16-bit PCM, left channel) | Verified in code |
| Audio Output | MAX98357A digital I2S amplifier (`I2S_NUM_1`, 16 kHz, 16-bit mono PCM) | Verified in code |
| Speaker Rating | Connected to MAX98357A outputs | Exact impedance/wattage **Not verified** |
| TFT Display | 1.8" ST7735 SPI TFT, `160 × 128` landscape (`INITR_BLACKTAB`, `setRotation(1)`) | Verified in code |
| Camera | OV2640 DVP 8-bit parallel (`XCLK = 20 MHz`, `PIXFORMAT_RGB565`, `FRAMESIZE_QQVGA` `160 × 120`) | Verified in code |
| OLED Display | SSD1306 I2C OLED, `128 × 64`, I2C address `0x3C`, `OLED_RESET = -1` | Verified in code |
| Button | Onboard `BOOT` button on `GPIO0` (active LOW, internal `INPUT_PULLUP`) | Verified in code |
| Power Rails | `3.3V` and `5V` rails used by peripherals | Verified in Test 01–03 comments |

---

## 3. Supported Peripherals & Components

| Component | Interface | Used In |
|---|---|---|
| INMP441 MEMS Microphone | I2S (`I2S_NUM_0`, RX) | Test 01 |
| MAX98357A Class-D Amplifier + Speaker | I2S (`I2S_NUM_1`, TX) | Test 01 |
| 1.8" ST7735 SPI TFT Display (`160 × 128`) | SPI (`MOSI`, `SCLK`, `CS`, `D/C`, `RST`, `BL`) | Test 01, Test 02, Test 03 |
| OV2640 Camera Module | DVP 8-bit Parallel + SCCB (`SIOD`/`SIOC`) | Test 03 |
| SSD1306 OLED Display (`128 × 64`) | I2C (`SDA`/`SCL`, address `0x3C`) | Test 04 |
| `BOOT` Push Button | Digital Input (`GPIO0`, `INPUT_PULLUP`) | Test 01 |

---

## 4. Required Software & Arduino Libraries

- **Arduino IDE** 2.x (recommended)
- **ESP32 Board Package:** `esp32 by Espressif Systems` **version 3.x** (required for `ESP_I2S.h` in Test 01)

Third-party libraries remain the property of their respective authors (see [NOTICE](NOTICE)):

| Library | Source | Used In |
|---|---|---|
| `ESP_I2S.h` | Built into ESP32 Arduino Core 3.x | Test 01 |
| `SPI.h` | Built into ESP32 Arduino Core | Test 01, Test 02, Test 03 |
| `Wire.h` | Built into ESP32 Arduino Core | Test 04 |
| `esp_camera.h` | Built into ESP32 Arduino Core | Test 03 |
| **Adafruit GFX Library** | Arduino Library Manager | Test 01, Test 02, Test 03, Test 04 |
| **Adafruit ST7735 and ST7789 Library** | Arduino Library Manager | Test 01, Test 02, Test 03 |
| **Adafruit SSD1306** | Arduino Library Manager | Test 04 |
| **Adafruit BusIO** | Auto-installed dependency | Test 01, Test 02, Test 03, Test 04 |

---

## 5. Installation & Arduino IDE Setup

1. Install **Arduino IDE 2.x**.
2. Open **Tools → Board → Boards Manager…**, search for `esp32`, and install **`esp32 by Espressif Systems`** (**3.x**).
3. Open **Sketch → Include Library → Manage Libraries…** and install:
   - `Adafruit GFX Library`
   - `Adafruit ST7735 and ST7789 Library`
   - `Adafruit SSD1306`
4. Select your board settings under **Tools**:
   - **Board:** `ESP32S3 Dev Module`
   - **Port:** Your ESP32-S3 COM port
   - **USB CDC On Boot:** `Enabled` (if using native USB Serial)
   - **PSRAM:** `OPI PSRAM` *(recommended for Tests 01 & 03)*
   - **Flash Size:** Match your module (`Not verified` in repo; commonly `8MB` or `16MB`)
5. Set **Serial Monitor** baud rate to **`115200`**.

---

## 6. Repository Directory Structure

Existing test folder paths are intentionally preserved so every Arduino sketch continues to open and compile in place without breaking references.

```text
D:\esp32-s3-expansion-board
│
├── README.md                                     # Main OceanLabz documentation
├── LICENSE                                       # All Rights Reserved proprietary license
├── NOTICE                                        # Copyright & third-party library attributions
├── CONTRIBUTING.md                               # Contribution & issue reporting guidelines
│
├── 01_Microphone_Speaker_Test
│   ├── 01_Microphone_Speaker_Test.ino            # Voice recorder (record first, play after) + TFT status
│   └── 01_Microphone_Speaker_Test.ino.bak        # Backup of original live mic-to-speaker test
│
├── 02_TFT_Display_Test
│   └── 02_TFT_Display_Test.ino                   # 1.8" ST7735 SPI TFT graphics & color-cycle test
│
├── 03_Camera_Test
│   ├── 01_camera_test
│   │   └── 01_camera_test.ino                    # Live OV2640 RGB565 QQVGA preview on ST7735 TFT
│   └── 03_Camera_Test.ino.bak                    # Backup of earlier camera placeholder
│
├── 04_OLED_display_test
│   └── OLED_display_test
│       └── OLED_display_test.ino                 # 128x64 I2C SSD1306 OLED demo & counter
│
├── docs
│   ├── hardware-guide.md                         # Master power-rail, GPIO & integration reference
│   └── circuit-diagrams
│       ├── 01_voice_recorder_circuit.svg         # Branded circuit diagram — Test 01
│       ├── 02_tft_display_circuit.svg            # Branded circuit diagram — Test 02
│       ├── 03_camera_tft_circuit.svg             # Branded circuit diagram — Test 03
│       └── 04_oled_display_circuit.svg           # Branded circuit diagram — Test 04
│
└── assets
    ├── oceanlabz-logo
    │   └── oceanlabz-logo.svg                    # Official OceanLabz vector logo
    └── branding
        └── oceanlabz-banner.svg                  # Official OceanLabz README header banner
```

---

## 7. Test Index

| # | Test Name | Sketch Path | Circuit Diagram | Primary Hardware |
|---|---|---|---|---|
| 01 | [Voice Recorder + TFT Status](#test-01--voice-recorder-inmp441--max98357a--st7735-tft) | `01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino` | [SVG](docs/circuit-diagrams/01_voice_recorder_circuit.svg) | INMP441, MAX98357A + Speaker, ST7735 TFT, BOOT |
| 02 | [1.8" ST7735 TFT Display Test](#test-02--18-st7735-spi-tft-display-test) | `02_TFT_Display_Test/02_TFT_Display_Test.ino` | [SVG](docs/circuit-diagrams/02_tft_display_circuit.svg) | 1.8" ST7735 SPI TFT |
| 03 | [Live OV2640 Camera Preview](#test-03--live-ov2640-camera-preview-on-18-tft) | `03_Camera_Test/01_camera_test/01_camera_test.ino` | [SVG](docs/circuit-diagrams/03_camera_tft_circuit.svg) | OV2640 Camera, 1.8" ST7735 SPI TFT |
| 04 | [I2C SSD1306 OLED Display Test](#test-04--i2c-ssd1306-oled-display-test-128x64) | `04_OLED_display_test/OLED_display_test/OLED_display_test.ino` | [SVG](docs/circuit-diagrams/04_oled_display_circuit.svg) | SSD1306 I2C OLED (`128 × 64`, `0x3C`) |

---

## 8. Individual Test Documentation

---

### Test 01 — Voice Recorder (INMP441 + MAX98357A + ST7735 TFT)

**Code Reference:** [`01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino`](01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino)

#### Purpose
Combines the **INMP441 microphone**, **MAX98357A amplifier + speaker**, **1.8" ST7735 TFT**, and **`BOOT` button** into a **record-first, play-after** voice recorder. Holding `BOOT` records into RAM/PSRAM with the speaker completely silent; releasing `BOOT` stops recording and plays back the captured audio.

#### Hardware Components Required
- ESP32-S3 Expansion Board (with onboard `BOOT` button on `GPIO0`)
- INMP441 digital I2S microphone
- MAX98357A digital I2S amplifier module + speaker (exact rating: **Not verified**)
- 1.8" ST7735 SPI TFT display (`160 × 128`)

#### Circuit Diagram

![Test 01 — OceanLabz Voice Recorder Circuit Diagram](docs/circuit-diagrams/01_voice_recorder_circuit.svg)

#### GPIO Pin Connections

**INMP441 Microphone (`I2S_NUM_0` — RX, 16 kHz, 32-bit frame, Left channel):**

| INMP441 Pin | ESP32-S3 Connection | Notes |
|---|---|---|
| `VDD` | `3.3V` | Do **not** connect to `5V` |
| `GND` | `GND` | Common ground |
| `L/R` | `GND` | Selects **Left** channel |
| `SD` | `GPIO42` | Serial data out |
| `WS` | `GPIO1` | Word select (`LRCLK`) |
| `SCK` | `GPIO2` | Bit clock |

**MAX98357A Amplifier (`I2S_NUM_1` — TX, 16 kHz, 16-bit mono PCM):**

| MAX98357A Pin | ESP32-S3 Connection | Notes |
|---|---|---|
| `VIN` | `5V` | Amplifier power |
| `GND` | `GND` | Common ground |
| `GAIN` | `GND` | Fixed gain tie |
| `LRC` | `GPIO46` | Left/right clock |
| `DIN` | `GPIO41` | Digital audio data in |
| `BCLK` | `GPIO14` | Bit clock |

**1.8" ST7735 TFT Display & BOOT Button:**

| Signal | ESP32-S3 Connection | Notes |
|---|---|---|
| TFT `VCC` / `GND` | `3.3V` / `GND` | Common ground |
| TFT `BL` / `CLK` / `DIN` | `GPIO19` / `GPIO45` / `GPIO21` | Backlight, SCLK, MOSI |
| TFT `D/C` / `CS` / `RST` | `GPIO47` / `GPIO3` / `GPIO20` | Control lines |
| `BOOT` Button | `GPIO0` | Active `LOW`, `INPUT_PULLUP` |

#### Required Libraries
- `ESP_I2S.h` *(ESP32 Core 3.x)*, `SPI.h`, **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**

#### How to Upload & Expected Output
1. Open `01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino`, select `ESP32S3 Dev Module`, enable `PSRAM: OPI PSRAM` if available, and click **Upload**.
2. Open Serial Monitor at **`115200` baud**.
3. **TFT States:** `READY` (cyan) → hold `BOOT` for `RECORDING...` (red dot + red text, speaker silent) → release `BOOT` for `PLAYING...` (green triangle + green text) → `PLAYBACK COMPLETE` (green) → returns to `READY` after 2 s.
4. **Recording capacity:** Up to **10 s** (~312 KB) in PSRAM, or up to **3 s** (~94 KB) in internal RAM fallback (≥ 64 KB free heap kept).
5. **Status:** Compile-verified for `esp32:esp32:esp32s3` (Core `3.3.12`); physical end-to-end verification **Not verified** in this session.

---

### Test 02 — 1.8" ST7735 SPI TFT Display Test

**Code Reference:** [`02_TFT_Display_Test/02_TFT_Display_Test.ino`](02_TFT_Display_Test/02_TFT_Display_Test.ino)

#### Purpose
Verifies the **1.8" ST7735 SPI TFT display** wiring, backlight control, SPI bus, shapes/text rendering, and full-screen color refreshes.

#### Hardware Components Required
- ESP32-S3 Expansion Board
- 1.8" ST7735 SPI TFT display (`160 × 128` landscape)

#### Circuit Diagram

![Test 02 — OceanLabz ST7735 TFT Circuit Diagram](docs/circuit-diagrams/02_tft_display_circuit.svg)

#### GPIO Pin Connections

| TFT Pin | ESP32-S3 Connection | Notes |
|---|---|---|
| `VCC` / `GND` | `3.3V` / `GND` | Display power & ground |
| `BL` | `GPIO19` | Backlight (`HIGH` = ON) |
| `CLK` (`SCLK`) | `GPIO45` | SPI clock |
| `DIN` (`MOSI`) | `GPIO21` | SPI data (`MISO` unused = `-1`) |
| `D/C` | `GPIO47` | Data / Command |
| `CS` | `GPIO3` | Chip select |
| `RST` | `GPIO20` | Display reset |

#### Required Libraries
- `SPI.h`, **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**

#### How to Upload & Expected Output
1. Upload `02_TFT_Display_Test/02_TFT_Display_Test.ino`.
2. **Startup screen:** Black background with `"ESP32-S3"`, `"TFT DISPLAY TEST"`, 3 filled rectangles (Red/Green/Blue), and a yellow circle outline. *(Code note: `"DISPLAY WORKING!"` is drawn at `y = 145`, which is clipped in `160 × 128` landscape mode.)*
3. **Loop:** Cycles full-screen **RED → GREEN → BLUE → BLACK** (1 s each after 2 s pause). Serial prints `TFT test completed!`.
4. **Status:** Previously confirmed working by user; **Not verified** in this session.

---

### Test 03 — Live OV2640 Camera Preview on 1.8" TFT

**Code Reference:** [`03_Camera_Test/01_camera_test/01_camera_test.ino`](03_Camera_Test/01_camera_test/01_camera_test.ino)

#### Purpose
Streams live frames from the **OV2640** camera in direct **`PIXFORMAT_RGB565`** at **`FRAMESIZE_QQVGA` (`160 × 120`)** to the **1.8" ST7735 TFT (`160 × 128`)** centered vertically (`y = 4`). No JPEG decoder library is required.

#### Hardware Components Required
- ESP32-S3 Expansion Board
- OV2640 DVP camera module *(exact onboard power/GND rails: **Not verified**)*
- 1.8" ST7735 SPI TFT display (`160 × 128`)

#### Circuit Diagram

![Test 03 — OceanLabz OV2640 Camera + ST7735 TFT Circuit Diagram](docs/circuit-diagrams/03_camera_tft_circuit.svg)

#### GPIO Pin Connections

**OV2640 Camera (DVP 8-bit Parallel + SCCB):**

| Camera Signal | ESP32-S3 GPIO | Camera Signal | ESP32-S3 GPIO |
|---|---|---|---|
| `XCLK` (20 MHz) | `GPIO15` | `D2 / Y4` | `GPIO8` |
| `PCLK` | `GPIO13` | `D3 / Y5` | `GPIO10` |
| `VSYNC` | `GPIO6` | `D4 / Y6` | `GPIO12` |
| `HREF` | `GPIO7` | `D5 / Y7` | `GPIO18` |
| `SIOD` (SDA) | `GPIO4` | `D6 / Y8` | `GPIO17` |
| `SIOC` (SCL) | `GPIO5` | `D7 / Y9` | `GPIO16` |
| `D0 / Y2` | `GPIO11` | `PWDN` | `-1` (N/C) |
| `D1 / Y3` | `GPIO9` | `RESET` | `-1` (N/C) |

**1.8" ST7735 TFT:** Same pins as Test 02 (`VCC=3.3V`, `GND=GND`, `BL=19`, `CLK=45`, `DIN=21`, `D/C=47`, `CS=3`, `RST=20`).

#### Required Libraries
- `esp_camera.h`, `SPI.h`, **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library**

#### How to Upload & Expected Output
1. Open `03_Camera_Test/01_camera_test/01_camera_test.ino`, enable **`Tools → PSRAM → OPI PSRAM`**, and click **Upload**.
2. TFT displays `"Starting camera..."` → `"LIVE CAMERA"` → continuous live `160 × 120` preview centered at `(0, 4)`.
3. Serial (`115200` baud) prints `"ESP32-S3 CAMERA TFT LIVE PREVIEW"`, `"Camera initialized successfully!"`, `"Camera and TFT ready!"`.
4. **Status:** **Not verified** in this session.

---

### Test 04 — I2C SSD1306 OLED Display Test (128×64)

**Code Reference:** [`04_OLED_display_test/OLED_display_test/OLED_display_test.ino`](04_OLED_display_test/OLED_display_test/OLED_display_test.ino)

#### Purpose
Verifies an **I2C SSD1306 OLED (`128 × 64`, address `0x3C`)** using `Wire.begin(21, 45)`. Shows an `"OCEANLABZ"` startup splash screen followed by a live counter incrementing every second.

#### Hardware Components Required
- ESP32-S3 Expansion Board
- SSD1306 I2C OLED display (`128 × 64`, address `0x3C`)

#### Circuit Diagram

![Test 04 — OceanLabz SSD1306 OLED Circuit Diagram](docs/circuit-diagrams/04_oled_display_circuit.svg)

#### GPIO Pin Connections

| OLED Pin | ESP32-S3 Connection | Notes |
|---|---|---|
| `VCC` | `3.3V`* | *Voltage not stated in sketch; verify your OLED supports `3.3V` |
| `GND` | `GND` | Common ground |
| `SDA` | `GPIO21` | **Shared with TFT `MOSI` — disconnect TFT** |
| `SCL` | `GPIO45` | **Shared with TFT `SCLK` — disconnect TFT** |
| `RST` | N/C | `OLED_RESET = -1` |

#### Required Libraries
- `Wire.h`, **Adafruit GFX Library**, **Adafruit SSD1306**

#### How to Upload & Expected Output
1. Disconnect the ST7735 TFT if it shares `GPIO21`/`GPIO45`.
2. Upload `04_OLED_display_test/OLED_display_test/OLED_display_test.ino`.
3. **OLED:** Displays `"OCEANLABZ"` / `"ESP32 Expansion"` / `"OLED DISPLAY OK"` for 2 s, then `"OLED DEMO"` with `"Count: 0, 1, 2..."` updating every 1 s.
4. **Serial:** `OLED initialized successfully!` (or `OLED initialization failed!` if missing at `0x3C`).
5. **Status:** **Not verified** in this session.

---

## 9. Board Pinout & Shared GPIO Notes

See [docs/hardware-guide.md](docs/hardware-guide.md) for the complete 27-pin allocation table. Key notes:
- **Shared display pins:** `GPIO21` (`TFT DIN` / `OLED SDA`) and `GPIO45` (`TFT CLK` / `OLED SCL`) — use only one display at a time.
- **Strapping pins:** `GPIO3`, `GPIO45`, `GPIO46`.
- **Native USB pins:** `GPIO19` (`D−`), `GPIO20` (`D+`).

---

## 10. Backup & Archived Files

| Backup File | Description |
|---|---|
| `01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino.bak` | Original live mic-to-speaker streaming test |
| `03_Camera_Test/03_Camera_Test.ino.bak` | Earlier camera placeholder before live OV2640 preview |

---

## 11. General Troubleshooting

| Issue | Likely Cause | Fix |
|---|---|---|
| Upload hangs at `Connecting...` | Board not in download mode | Hold `BOOT`, tap `RESET`, release `BOOT` |
| `ESP_I2S.h: No such file or directory` | ESP32 Core 2.x installed | Update to **ESP32 Core 3.x** |
| TFT & OLED interfere | Both use `GPIO21` / `GPIO45` | Connect only one display at a time |
| Camera / Voice Recorder runs out of memory | PSRAM disabled | Enable **Tools → PSRAM → OPI PSRAM** |
| TFT colors garbled / shifted | Wrong ST7735 tab option | Try `INITR_GREENTAB` or `INITR_REDTAB` |
| OLED initialization failed | Wrong address or swapped wires | Check `SDA=21`, `SCL=45`, try `0x3D` if not `0x3C` |

---

## 12. Copyright, License & Permissions

**© 2026 OceanLabz. All Rights Reserved.**

All original source code, Arduino sketches, circuit diagrams, SVG illustrations, logos, and documentation in this repository are the proprietary intellectual property of **OceanLabz** ([https://oceanlabz.com](https://oceanlabz.com)). Unauthorized copying, redistribution, modification, or commercial use is prohibited without prior written permission from OceanLabz, except where applicable law provides otherwise.

- Full terms: **[LICENSE](LICENSE)**
- Ownership & third-party library attributions: **[NOTICE](NOTICE)**
- Contribution guidelines: **[CONTRIBUTING.md](CONTRIBUTING.md)**

> *Third-party libraries (Espressif ESP32 Core, Adafruit GFX, Adafruit ST7735/ST7789, Adafruit SSD1306, Adafruit BusIO) remain the property of their respective owners under their original license terms.*

---

<p align="center">
  <strong>Built and documented by <a href="https://oceanlabz.com">OceanLabz</a>.</strong><br>
  Discover more ESP32 projects, tutorials, and electronics resources at <a href="https://oceanlabz.com">https://oceanlabz.com</a>.<br>
  <sub>Explore. Build. Innovate. • © 2026 OceanLabz. All Rights Reserved.</sub>
</p>
