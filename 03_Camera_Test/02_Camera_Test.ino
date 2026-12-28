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
 * Hardware Test: 03 - Live OV2640 Camera Preview on 1.8" ST7735 TFT
 *
 * Note: Third-party libraries (esp_camera, SPI, Adafruit GFX,
 * Adafruit ST7735) remain under their own respective licenses.
 */

#include "esp_camera.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ==========================================
// TFT DISPLAY PINS - ST7735
// ==========================================
#define TFT_CS    3
#define TFT_DC    47
#define TFT_RST   20
#define TFT_BL    19
#define TFT_SCLK  45
#define TFT_MOSI  21

#define SCREEN_WIDTH  160
#define SCREEN_HEIGHT 128

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// ==========================================
// OV2640 CAMERA PINS
// ==========================================
#define CAM_PIN_PWDN   -1
#define CAM_PIN_RESET  -1
#define CAM_PIN_XCLK   15
#define CAM_PIN_PCLK   13
#define CAM_PIN_VSYNC  6
#define CAM_PIN_HREF   7

#define CAM_PIN_SIOD   4
#define CAM_PIN_SIOC   5

#define CAM_PIN_D0     11
#define CAM_PIN_D1     9
#define CAM_PIN_D2     8
#define CAM_PIN_D3     10
#define CAM_PIN_D4     12
#define CAM_PIN_D5     18
#define CAM_PIN_D6     17
#define CAM_PIN_D7     16

// ==========================================
// CAMERA FRAME SETTINGS
// ==========================================
#define FRAME_WIDTH   160
#define FRAME_HEIGHT  120

// Camera RGB565 buffer converted for TFT
uint16_t *displayBuffer = nullptr;

bool cameraReady = false;

// ==========================================
// TFT STATUS SCREEN
// ==========================================
void showStatus(const char *message) {
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(8, 15);
  tft.println("ESP32-S3");

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(8, 55);
  tft.println(message);
}

// ==========================================
// CAMERA INITIALIZATION
// ==========================================
bool initCamera() {

  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = CAM_PIN_D0;
  config.pin_d1 = CAM_PIN_D1;
  config.pin_d2 = CAM_PIN_D2;
  config.pin_d3 = CAM_PIN_D3;
  config.pin_d4 = CAM_PIN_D4;
  config.pin_d5 = CAM_PIN_D5;
  config.pin_d6 = CAM_PIN_D6;
  config.pin_d7 = CAM_PIN_D7;

  config.pin_xclk = CAM_PIN_XCLK;
  config.pin_pclk = CAM_PIN_PCLK;
  config.pin_vsync = CAM_PIN_VSYNC;
  config.pin_href = CAM_PIN_HREF;

  config.pin_sccb_sda = CAM_PIN_SIOD;
  config.pin_sccb_scl = CAM_PIN_SIOC;

  config.pin_pwdn = CAM_PIN_PWDN;
  config.pin_reset = CAM_PIN_RESET;

  config.xclk_freq_hz = 20000000;

  // Direct RGB565 output (no JPEG decoding required)
  config.pixel_format = PIXFORMAT_RGB565;

  // Exactly matches our TFT preview dimensions
  config.frame_size = FRAMESIZE_QQVGA;

  config.fb_count = 2;
  config.grab_mode = CAMERA_GRAB_LATEST;

  if (psramFound()) {
    config.fb_location = CAMERA_FB_IN_PSRAM;
  } else {
    config.fb_location = CAMERA_FB_IN_DRAM;
    config.fb_count = 1;
  }

  esp_err_t err = esp_camera_init(&config);

  if (err != ESP_OK) {
    Serial.printf("Camera initialization failed: 0x%x\n", err);
    return false;
  }

  sensor_t *sensor = esp_camera_sensor_get();

  if (sensor != nullptr) {
    sensor->set_framesize(sensor, FRAMESIZE_QQVGA);
    sensor->set_vflip(sensor, 1);
    sensor->set_brightness(sensor, 1);
    sensor->set_saturation(sensor, 0);
  }

  Serial.println("Camera initialized successfully!");

  return true;
}

// ==========================================
// DISPLAY CAMERA FRAME
// ==========================================
void displayCameraFrame(camera_fb_t *fb) {

  if (fb == nullptr || displayBuffer == nullptr) {
    return;
  }

  if (fb->format != PIXFORMAT_RGB565 ||
      fb->width != FRAME_WIDTH ||
      fb->height != FRAME_HEIGHT) {
    Serial.println("Unexpected camera frame format or size");
    return;
  }

  // Convert camera RGB565 byte order for Adafruit GFX
  const uint8_t *src = fb->buf;

  const size_t pixelCount = FRAME_WIDTH * FRAME_HEIGHT;

  for (size_t i = 0; i < pixelCount; i++) {

    uint16_t pixel =
      ((uint16_t)src[i * 2] << 8) |
      src[i * 2 + 1];

    displayBuffer[i] = pixel;
  }

  // Display the 160 x 120 camera image
  // Centered vertically on the 160 x 128 TFT
  tft.drawRGBBitmap(
    0,
    4,
    displayBuffer,
    FRAME_WIDTH,
    FRAME_HEIGHT
  );
}

// ==========================================
// SETUP
// ==========================================
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32-S3 CAMERA TFT LIVE PREVIEW");

  // Initialize TFT backlight
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // Initialize SPI with your TFT pins
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  // Initialize ST7735
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  showStatus("Starting camera...");

  Serial.println("Initializing OV2640 camera...");

  // Initialize camera
  cameraReady = initCamera();

  if (!cameraReady) {

    showStatus("CAMERA ERROR!");

    Serial.println("Check camera wiring and PSRAM settings.");

    while (true) {
      delay(1000);
    }
  }

  // Allocate TFT image buffer
  displayBuffer = (uint16_t *)malloc(
    FRAME_WIDTH * FRAME_HEIGHT * sizeof(uint16_t)
  );

  if (displayBuffer == nullptr) {

    showStatus("MEMORY ERROR!");

    Serial.println("Unable to allocate display buffer.");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("Camera and TFT ready!");

  showStatus("LIVE CAMERA");

  delay(1000);

  tft.fillScreen(ST77XX_BLACK);
}

// ==========================================
// MAIN LIVE PREVIEW LOOP
// ==========================================
void loop() {

  if (!cameraReady) {
    delay(100);
    return;
  }

  // Capture a camera frame
  camera_fb_t *fb = esp_camera_fb_get();

  if (fb == nullptr) {
    Serial.println("Camera frame capture failed!");
    delay(50);
    return;
  }

  // Display the captured image
  displayCameraFrame(fb);

  // Always return the camera frame buffer
  esp_camera_fb_return(fb);
}
