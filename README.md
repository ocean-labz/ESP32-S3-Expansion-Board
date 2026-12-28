# OceanLabz ESP32-S3 Expansion Board

Hardware test sketches and pinout documentation for the [OceanLabz](https://oceanlabz.com) ESP32-S3 Expansion Board.

For the full 27-pin GPIO table and power-rail notes, see [docs/hardware-guide.md](docs/hardware-guide.md).

## Hardware Overview

| Feature | Details |
|---|---|
| MCU | ESP32-S3 (`OPI PSRAM` supported; DRAM fallback in Test 01) |
| Audio In | INMP441 I2S MEMS microphone (`I2S_NUM_0`, 16 kHz, 32-bit frame to 16-bit PCM, left channel) |
| Audio Out | MAX98357A I2S amplifier + speaker (`I2S_NUM_1`, 16 kHz, 16-bit mono PCM) |
| TFT Display | 1.8" ST7735 SPI TFT, 160x128 landscape (`INITR_BLACKTAB`, `setRotation(1)`) |
| Camera | OV2640 8-bit DVP (`XCLK` 20 MHz, `PIXFORMAT_RGB565`, `FRAMESIZE_QQVGA` 160x120) |
| OLED Display | SSD1306 I2C OLED, 128x64, address `0x3C`, `OLED_RESET = -1` |
| Button | Onboard `BOOT` button on `GPIO0` (active LOW, `INPUT_PULLUP`) |
| Power Rails | `3.3V` (INMP441, ST7735, SSD1306*) and `5V` (MAX98357A) |

*Verify exact flash size, PSRAM capacity, speaker rating, camera power rails, and SSD1306 supply voltage against your board revision.*

## Setup

1. Install **Arduino IDE 2.x**.
2. In **Tools -> Board -> Boards Manager**, install **esp32 by Espressif Systems (3.x)**. Version 3.x is required for `ESP_I2S.h` in Test 01.
3. In **Sketch -> Include Library -> Manage Libraries**, install:
   - `Adafruit GFX Library`
   - `Adafruit ST7735 and ST7789 Library`
   - `Adafruit SSD1306` (`Adafruit BusIO` installs automatically)
4. Select board options under **Tools**:
   - **Board:** `ESP32S3 Dev Module`
   - **Port:** your ESP32-S3 COM port
   - **USB CDC On Boot:** `Enabled` (if using native USB Serial)
   - **PSRAM:** `OPI PSRAM` (recommended for Tests 01 and 03)
   - **Flash Size:** match your module (commonly `8MB` or `16MB`)
5. Set Serial Monitor to **115200 baud**.

## Repository Structure

```text
01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino   Voice recorder + TFT status
02_TFT_Display_Test/02_TFT_Display_Test.ino                 1.8" ST7735 SPI TFT test
03_Camera_Test/02_Camera_Test.ino                           Live OV2640 preview on TFT
04_OLED_Display_test/04_OLED_Display_test.ino               128x64 SSD1306 I2C OLED test
docs/hardware-guide.md                                      Power rails & GPIO matrix
docs/circuit-diagrams/                                      Pinout diagrams (SVG)
```

## Hardware Tests

| # | Test | Sketch | Diagram |
|---|---|---|---|
| 01 | [Voice Recorder](#01-voice-recorder) | [`01_Microphone_Speaker_Test.ino`](01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino) | [SVG](docs/circuit-diagrams/01_voice_recorder_circuit.svg) |
| 02 | [ST7735 TFT Display](#02-st7735-tft-display) | [`02_TFT_Display_Test.ino`](02_TFT_Display_Test/02_TFT_Display_Test.ino) | [SVG](docs/circuit-diagrams/02_tft_display_circuit.svg) |
| 03 | [OV2640 Camera Preview](#03-ov2640-camera-preview) | [`02_Camera_Test.ino`](03_Camera_Test/02_Camera_Test.ino) | [SVG](docs/circuit-diagrams/03_camera_tft_circuit.svg) |
| 04 | [SSD1306 OLED Display](#04-ssd1306-oled-display) | [`04_OLED_Display_test.ino`](04_OLED_Display_test/04_OLED_Display_test.ino) | [SVG](docs/circuit-diagrams/04_oled_display_circuit.svg) |

---

### 01. Voice Recorder

Sketch: [`01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino`](01_Microphone_Speaker_Test/01_Microphone_Speaker_Test.ino)

Records audio from the INMP441 microphone while `BOOT` (`GPIO0`) is held, keeps the speaker muted during recording, then plays back the captured audio through the MAX98357A amplifier when released. Status is shown on the ST7735 TFT.

- **Buffer:** up to 10 s (~312 KB) in PSRAM, or up to 3 s (~94 KB) in internal RAM (keeps >= 64 KB free heap).
- **Libraries:** `ESP_I2S.h` (ESP32 Core 3.x), `SPI.h`, `Adafruit GFX`, `Adafruit ST7735 and ST7789`.
- **TFT states:** `READY` -> `RECORDING...` (hold `BOOT`) -> `PLAYING...` (release `BOOT`) -> `PLAYBACK COMPLETE` -> `READY`.

![Voice Recorder Pinout Diagram](docs/circuit-diagrams/01_voice_recorder_circuit.svg)

| Peripheral | Pin | ESP32-S3 | Notes |
|---|---|---|---|
| INMP441 | `VDD` / `GND` / `L/R` | `3.3V` / `GND` / `GND` | Do not connect `VDD` to `5V`; `L/R` to `GND` selects left channel |
| INMP441 | `SD` / `WS` / `SCK` | `GPIO42` / `GPIO1` / `GPIO2` | `I2S_NUM_0` RX |
| MAX98357A | `VIN` / `GND` / `GAIN` | `5V` / `GND` / `GND` | Fixed gain tie |
| MAX98357A | `LRC` / `DIN` / `BCLK` | `GPIO46` / `GPIO41` / `GPIO14` | `I2S_NUM_1` TX |
| ST7735 TFT | `VCC` / `GND` | `3.3V` / `GND` | Common ground |
| ST7735 TFT | `BL` / `CLK` / `DIN` | `GPIO19` / `GPIO45` / `GPIO21` | Backlight, SCLK, MOSI |
| ST7735 TFT | `D/C` / `CS` / `RST` | `GPIO47` / `GPIO3` / `GPIO20` | Control lines |
| Button | `BOOT` | `GPIO0` | Active LOW, `INPUT_PULLUP` |

---

### 02. ST7735 TFT Display

Sketch: [`02_TFT_Display_Test/02_TFT_Display_Test.ino`](02_TFT_Display_Test/02_TFT_Display_Test.ino)

Tests wiring, backlight control, SPI rendering, and full-screen color refreshes on the 1.8" ST7735 TFT (`160x128` landscape).

- **Libraries:** `SPI.h`, `Adafruit GFX`, `Adafruit ST7735 and ST7789`.
- **Expected output:** Displays text, RGB rectangles, and a yellow circle, then cycles red -> green -> blue -> black (1 s each). Serial prints `TFT test completed!`. Note: `"DISPLAY WORKING!"` is drawn at `y = 145` and is clipped in `160x128` landscape mode.

![ST7735 TFT Display Pinout Diagram](docs/circuit-diagrams/02_tft_display_circuit.svg)

| TFT Pin | ESP32-S3 | Notes |
|---|---|---|
| `VCC` / `GND` | `3.3V` / `GND` | Power and ground |
| `BL` | `GPIO19` | Backlight (`HIGH` = ON) |
| `CLK` (`SCLK`) | `GPIO45` | SPI clock |
| `DIN` (`MOSI`) | `GPIO21` | SPI data (`MISO` unused) |
| `D/C` | `GPIO47` | Data/command |
| `CS` | `GPIO3` | Chip select |
| `RST` | `GPIO20` | Reset |

---

### 03. OV2640 Camera Preview

Sketch: [`03_Camera_Test/02_Camera_Test.ino`](03_Camera_Test/02_Camera_Test.ino)

Captures `PIXFORMAT_RGB565` `QQVGA` (`160x120`) frames from the OV2640 and draws them live to the ST7735 TFT centered vertically at `y = 4`. No JPEG decoder is required.

- **Libraries:** `esp_camera.h`, `SPI.h`, `Adafruit GFX`, `Adafruit ST7735 and ST7789`.
- **Setting:** Enable **Tools -> PSRAM -> OPI PSRAM**.
- **Expected output:** TFT shows `Starting camera...`, then `LIVE CAMERA`, followed by the continuous preview. Serial prints `Camera initialized successfully!` and `Camera and TFT ready!`.

![OV2640 Camera and TFT Pinout Diagram](docs/circuit-diagrams/03_camera_tft_circuit.svg)

| Camera Signal | ESP32-S3 | Camera Signal | ESP32-S3 |
|---|---|---|---|
| `XCLK` (20 MHz) | `GPIO15` | `D2 / Y4` | `GPIO8` |
| `PCLK` | `GPIO13` | `D3 / Y5` | `GPIO10` |
| `VSYNC` | `GPIO6` | `D4 / Y6` | `GPIO12` |
| `HREF` | `GPIO7` | `D5 / Y7` | `GPIO18` |
| `SIOD` (SDA) | `GPIO4` | `D6 / Y8` | `GPIO17` |
| `SIOC` (SCL) | `GPIO5` | `D7 / Y9` | `GPIO16` |
| `D0 / Y2` | `GPIO11` | `PWDN` | `-1` (N/C) |
| `D1 / Y3` | `GPIO9` | `RESET` | `-1` (N/C) |

ST7735 TFT uses the same wiring as [Test 02](#02-st7735-tft-display).

---

### 04. SSD1306 OLED Display

Sketch: [`04_OLED_Display_test/04_OLED_Display_test.ino`](04_OLED_Display_test/04_OLED_Display_test.ino)

Initializes a `128x64` I2C SSD1306 OLED at address `0x3C` using `Wire.begin(21, 45)`, displays an `OCEANLABZ` splash screen for 2 s, then runs a 1-second counter.

- **Libraries:** `Wire.h`, `Adafruit GFX`, `Adafruit SSD1306`.
- **Important:** `GPIO21` and `GPIO45` are shared with the ST7735 TFT (`MOSI`/`SCLK`). Disconnect the TFT before running this test.
- **Expected output:** Splash screen -> `OLED DEMO` with incrementing `Count:`. Serial prints `OLED initialized successfully!`.

![SSD1306 OLED Display Pinout Diagram](docs/circuit-diagrams/04_oled_display_circuit.svg)

| OLED Pin | ESP32-S3 | Notes |
|---|---|---|
| `VCC` | `3.3V`* | Verify your OLED module supports `3.3V` |
| `GND` | `GND` | Common ground |
| `SDA` | `GPIO21` | Shared with TFT `MOSI` |
| `SCL` | `GPIO45` | Shared with TFT `SCLK` |
| `RST` | N/C | `OLED_RESET = -1` |

---

## Shared & Special Pins

- **Shared display pins:** `GPIO21` (`TFT DIN` / `OLED SDA`) and `GPIO45` (`TFT CLK` / `OLED SCL`) — use one display at a time.
- **Strapping pins:** `GPIO3`, `GPIO45`, `GPIO46`.
- **Native USB pins:** `GPIO19` (`D-`), `GPIO20` (`D+`).

## Troubleshooting

| Issue | Fix |
|---|---|
| Upload hangs at `Connecting...` | Hold `BOOT`, press `RESET`, release `BOOT`. |
| `ESP_I2S.h: No such file or directory` | Update to ESP32 Arduino Core 3.x. |
| TFT and OLED interfere | Both use `GPIO21` / `GPIO45`; connect only one display. |
| Camera or audio fails with low memory | Enable **Tools -> PSRAM -> OPI PSRAM**. |
| TFT colors inverted or offset | Try `INITR_GREENTAB` or `INITR_REDTAB`. |
| OLED initialization failed | Check `SDA=21`, `SCL=45`, and try I2C address `0x3D` instead of `0x3C`. |

## License

Copyright (c) 2026 [OceanLabz](https://oceanlabz.com). All rights reserved. Third-party libraries (Espressif ESP32 Core, Adafruit GFX, ST7735/ST7789, SSD1306, BusIO) remain under their respective licenses.
