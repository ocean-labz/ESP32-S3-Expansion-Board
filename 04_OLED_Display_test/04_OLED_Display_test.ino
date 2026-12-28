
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
 * Hardware Test: 04 - I2C SSD1306 OLED Display Test (128x64)
 *
 * Note: Third-party libraries (Wire, Adafruit GFX, Adafruit SSD1306)
 * remain under their own respective licenses.
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED resolution
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// OLED reset pin
#define OLED_RESET -1

// ESP32 expansion board pins
#define OLED_SDA 21
#define OLED_SCL 45

// OLED I2C address
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void setup() {

  Serial.begin(115200);

  // Initialize I2C
  Wire.begin(OLED_SDA, OLED_SCL);

  // Initialize OLED display
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println("OLED initialization failed!");

    while (1);
  }

  Serial.println("OLED initialized successfully!");

  // Clear screen
  display.clearDisplay();

  // Set text color
  display.setTextColor(SSD1306_WHITE);

  // Display title
  display.setTextSize(2);
  display.setCursor(15, 5);
  display.println("OCEANLABZ");

  // Subtitle
  display.setTextSize(1);
  display.setCursor(25, 30);
  display.println("ESP32 Expansion");

  // Separator
  display.drawLine(0, 45, 127, 45, SSD1306_WHITE);

  display.setCursor(20, 52);
  display.println("OLED DISPLAY OK");

  display.display();

  delay(2000);
}

void loop() {

  static int counter = 0;

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(30, 5);
  display.println("OLED DEMO");

  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(15, 30);
  display.print("Count: ");

  display.setCursor(45, 50);
  display.print(counter);

  display.display();

  counter++;

  delay(1000);
}
