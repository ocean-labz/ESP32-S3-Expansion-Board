/*
 * Project: ESP32-S3 Expansion Board
 * Brand: OceanLabz
 * Website: https://oceanlabz.com
 * Copyright (c) 2026 OceanLabz
 * All Rights Reserved.
 *
 * Unauthorized copying, redistribution, modification,
 * or commercial use is prohibited without prior written
 * permission from OceanLabz, except where applicable law
 * provides otherwise.
 *
 * Hardware Test: 02 - 1.8" ST7735 SPI TFT Display Test
 *
 * Note: Third-party libraries (SPI, Adafruit GFX, Adafruit ST7735)
 * remain under their own respective licenses.
 */

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// Your TFT pins
#define TFT_CS    3
#define TFT_DC    47
#define TFT_RST   20
#define TFT_BL    19
#define TFT_SCLK  45
#define TFT_MOSI  21

// Create display object
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);

  // Turn ON backlight
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // Configure SPI using your GPIO pins
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  // Initialize ST7735 display
  tft.initR(INITR_BLACKTAB);

  // Landscape orientation
  tft.setRotation(1);

  // Clear screen
  tft.fillScreen(ST77XX_BLACK);

  // Display title
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("ESP32-S3");

  // Display subtitle
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(10, 40);
  tft.println("TFT DISPLAY TEST");

  // Draw colored rectangles
  tft.fillRect(10, 65, 40, 30, ST77XX_RED);
  tft.fillRect(60, 65, 40, 30, ST77XX_GREEN);
  tft.fillRect(110, 65, 40, 30, ST77XX_BLUE);

  // Draw circle
  tft.drawCircle(80, 115, 15, ST77XX_YELLOW);

  // Display success message
  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(10, 145);
  tft.println("DISPLAY WORKING!");

  Serial.println("TFT test completed!");
}

void loop() {
  // Change screen color every 2 seconds
  delay(2000);

  tft.fillScreen(ST77XX_RED);
  delay(1000);

  tft.fillScreen(ST77XX_GREEN);
  delay(1000);

  tft.fillScreen(ST77XX_BLUE);
  delay(1000);

  tft.fillScreen(ST77XX_BLACK);
  delay(1000);
}
