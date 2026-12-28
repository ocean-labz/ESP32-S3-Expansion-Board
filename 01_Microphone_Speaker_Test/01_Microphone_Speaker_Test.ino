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
 * Hardware Test: 01 - Voice Recorder (INMP441 + MAX98357A + ST7735 TFT)
 *
 * Note: Third-party libraries (ESP_I2S, SPI, Adafruit GFX,
 * Adafruit ST7735) remain under their own respective licenses.
 */

/**
 * ============================================================
 *  01_Microphone_Speaker_Test — Voice Recorder (Record First,
 *  Play After) with 1.8" ST7735 TFT Status Display
 * ============================================================
 *  Board   : ESP32-S3 Expansion Board
 *  Backup  : Original live-stream sketch saved as
 *            01_Microphone_Speaker_Test.ino.bak
 *
 *  Workflow (4 states):
 *   1. READY             -> Wait for BOOT button (GPIO0)
 *   2. RECORDING         -> Press & hold BOOT: record from INMP441
 *                           into memory (speaker is completely silent)
 *   3. PLAYING           -> Release BOOT: stop mic, then play stored
 *                           audio through MAX98357A speaker
 *   4. PLAYBACK COMPLETE -> Stop speaker, wait 2 seconds, return to READY
 *
 *  Exact GPIO Connections (unchanged from working tests):
 *    INMP441 Microphone (I2S_NUM_0 - RX):
 *      VDD -> 3.3V, GND -> GND, L/R -> GND (Left channel)
 *      SD  -> GPIO42, WS -> GPIO1, SCK -> GPIO2
 *
 *    MAX98357A Amplifier (I2S_NUM_1 - TX):
 *      VIN -> 5V, GND -> GND, GAIN -> GND
 *      LRC -> GPIO46, DIN -> GPIO41, BCLK -> GPIO14
 *
 *    1.8" ST7735 TFT Display (SPI, 128x160):
 *      VCC -> 3.3V, GND -> GND
 *      BL  -> GPIO19, CLK -> GPIO45, DIN -> GPIO21
 *      D/C -> GPIO47, CS  -> GPIO3,  RST -> GPIO20
 *
 *    BOOT Button:
 *      GPIO0 (active LOW)
 *
 *  Libraries:
 *   - ESP_I2S.h (built into ESP32 Arduino Core 3.x)
 *   - SPI.h (built in)
 *   - Adafruit GFX Library
 *   - Adafruit ST7735 and ST7789 Library
 *
 *  Memory & Maximum Recording Duration (16 kHz, 16-bit mono = 32 KB/s):
 *   - If PSRAM is enabled  : allocates up to 10 seconds (~312 KB)
 *   - If PSRAM is disabled : safely allocates from internal RAM
 *                            (up to 3 seconds / ~94 KB, leaving >= 64 KB
 *                            free heap for system stability)
 *
 *  Serial Monitor: 115200 baud
 * ============================================================
 */

#include <ESP_I2S.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ============================================================
// Pin Definitions (exact working wiring — do not change)
// ============================================================
// INMP441 microphone
#define MIC_SD    42
#define MIC_WS     1
#define MIC_SCK    2

// MAX98357A amplifier
#define SPK_LRC   46
#define SPK_DIN   41
#define SPK_BCLK  14

// 1.8" ST7735 TFT display
#define TFT_CS     3
#define TFT_DC    47
#define TFT_RST   20
#define TFT_BL    19
#define TFT_SCLK  45
#define TFT_MOSI  21

// Onboard BOOT button (pressed = LOW)
#define BOOT_BTN   0

// ============================================================
// Audio Configuration (preserved from working mic/speaker test)
// ============================================================
const uint32_t SAMPLE_RATE = 16000;   // 16 kHz mono
const uint16_t CHUNK_LEN   = 256;     // Samples per read/write chunk
const int16_t  NOISE_GATE  = 30;      // Suppress very quiet hiss

// Maximum desired recording duration (seconds)
const uint32_t MAX_SEC_PSRAM = 10;    // 10 s * 16000 * 2 B = 320,000 bytes
const uint32_t MAX_SEC_RAM   = 3;     //  3 s * 16000 * 2 B =  96,000 bytes
const size_t   MIN_FREE_HEAP = 65536; // Keep at least 64 KB free in internal RAM

// Separate I2S peripherals: only one is active at a time
I2SClass i2sMic(I2S_NUM_0);
I2SClass i2sSpk(I2S_NUM_1);

// Small temporary buffers
int32_t micBuf[CHUNK_LEN];            // Raw 32-bit frames from INMP441
int16_t spkBuf[CHUNK_LEN];            // 16-bit PCM silence/playback buffer

// Recorded audio buffer (allocated once in setup())
int16_t* audioBuffer     = NULL;
size_t   maxSamples      = 0;         // Total capacity in 16-bit samples
size_t   recordedSamples = 0;         // Samples stored in current recording
bool     usedPsram       = false;
bool     bufferFull      = false;

// ============================================================
// TFT Display Object (preserved from working TFT test)
// ============================================================
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// ============================================================
// Program States
// ============================================================
enum AppState {
    STATE_READY,
    STATE_RECORDING,
    STATE_PLAYING,
    STATE_COMPLETE
};

AppState currentState = STATE_READY;

// ============================================================
// TFT Helper Functions (updated only on state transitions)
// ============================================================
void drawCenteredText(const char* text, int y, uint16_t color, uint8_t size) {
    int16_t x1, y1;
    uint16_t w, h;
    tft.setTextSize(size);
    tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    tft.setTextColor(color);
    tft.setCursor((tft.width() - (int)w) / 2, y);
    tft.print(text);
}

void showReadyScreen() {
    tft.fillScreen(ST77XX_BLACK);
    drawCenteredText("ESP32-S3 AUDIO TEST", 16, ST77XX_WHITE, 1);
    drawCenteredText("READY",               50, ST77XX_CYAN,  2);
    drawCenteredText("Hold BOOT to Record", 94, ST77XX_WHITE, 1);
}

void showRecordingScreen() {
    tft.fillScreen(ST77XX_BLACK);
    // Simple red recording indicator dot
    tft.fillCircle(tft.width() / 2, 22, 10, ST77XX_RED);
    drawCenteredText("RECORDING...",        46, ST77XX_RED,    2);
    drawCenteredText("Speak Now!",          76, ST77XX_WHITE,  1);
    drawCenteredText("Release BOOT to Stop", 98, ST77XX_YELLOW, 1);
}

void showPlayingScreen() {
    int cx = tft.width() / 2;
    tft.fillScreen(ST77XX_BLACK);
    // Simple green play triangle indicator
    tft.fillTriangle(cx - 8, 12, cx - 8, 32, cx + 10, 22, ST77XX_GREEN);
    drawCenteredText("PLAYING...",  46, ST77XX_GREEN, 2);
    drawCenteredText("Your Voice",  76, ST77XX_WHITE, 1);
    drawCenteredText("is Playing",  90, ST77XX_WHITE, 1);
}

void showCompleteScreen() {
    tft.fillScreen(ST77XX_BLACK);
    drawCenteredText("PLAYBACK",     28, ST77XX_GREEN, 2);
    drawCenteredText("COMPLETE",     50, ST77XX_GREEN, 2);
    drawCenteredText("Hold BOOT to", 84, ST77XX_WHITE, 1);
    drawCenteredText("Record Again", 98, ST77XX_WHITE, 1);
}

void showErrorScreen(const char* line1, const char* line2) {
    tft.fillScreen(ST77XX_BLACK);
    drawCenteredText("ERROR", 24, ST77XX_RED, 2);
    drawCenteredText(line1,   64, ST77XX_WHITE, 1);
    drawCenteredText(line2,   82, ST77XX_WHITE, 1);
}

// ============================================================
// Audio Buffer Allocation (safe for PSRAM or internal RAM)
// ============================================================
bool allocateAudioBuffer() {
    // Prefer PSRAM when available for longer recordings
    if (psramFound()) {
        size_t wantedSamples = SAMPLE_RATE * MAX_SEC_PSRAM;
        audioBuffer = (int16_t*)ps_malloc(wantedSamples * sizeof(int16_t));
        if (audioBuffer != NULL) {
            maxSamples = wantedSamples;
            usedPsram  = true;
            return true;
        }
    }

    // Fallback to internal RAM with safety margin
    size_t maxBlock = ESP.getMaxAllocHeap();
    if (maxBlock <= MIN_FREE_HEAP + (SAMPLE_RATE * sizeof(int16_t))) {
        Serial.println("ERROR: Not enough free RAM for audio buffer!");
        return false;
    }

    size_t safeBytes     = maxBlock - MIN_FREE_HEAP;
    size_t targetBytes   = SAMPLE_RATE * MAX_SEC_RAM * sizeof(int16_t);
    size_t allocBytes    = (safeBytes < targetBytes) ? safeBytes : targetBytes;
    size_t allocSamples  = allocBytes / sizeof(int16_t);

    audioBuffer = (int16_t*)malloc(allocSamples * sizeof(int16_t));
    if (audioBuffer == NULL) {
        Serial.println("ERROR: Audio buffer malloc() failed!");
        return false;
    }

    maxSamples = allocSamples;
    usedPsram  = false;
    return true;
}

// ============================================================
// I2S Start / Stop Helpers (keeps mic and speaker isolated)
// ============================================================
bool startMicI2S() {
    // INMP441 sends 24-bit data left-aligned in a 32-bit frame (L/R = GND -> LEFT)
    i2sMic.setPins(MIC_SCK, MIC_WS, -1, MIC_SD);
    if (!i2sMic.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT,
                      I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
        Serial.println("ERROR: Failed to start INMP441 microphone I2S!");
        return false;
    }

    // Discard one initial chunk to clear any startup noise
    i2sMic.readBytes((char*)micBuf, sizeof(micBuf));
    return true;
}

void stopMicI2S() {
    i2sMic.end();
}

bool startSpeakerI2S() {
    // MAX98357A plays standard 16-bit mono PCM at the same 16 kHz sample rate
    i2sSpk.setPins(SPK_BCLK, SPK_LRC, SPK_DIN, -1);
    if (!i2sSpk.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT,
                      I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
        Serial.println("ERROR: Failed to start MAX98357A speaker I2S!");
        return false;
    }
    return true;
}

void writeSilence() {
    memset(spkBuf, 0, sizeof(spkBuf));
    i2sSpk.write((const void*)spkBuf, sizeof(spkBuf));
}

void stopSpeakerI2S() {
    writeSilence();   // Prevent end-of-playback click/pop
    i2sSpk.end();
}

// ============================================================
// Recording and Playback Functions
// ============================================================
void recordOneChunk() {
    if (bufferFull) {
        delay(5);
        return;
    }

    size_t bytesRead = i2sMic.readBytes((char*)micBuf, sizeof(micBuf));
    size_t samples   = bytesRead / sizeof(int32_t);
    if (samples == 0) {
        return;
    }

    // Check remaining buffer space to prevent overflow
    size_t remaining = maxSamples - recordedSamples;
    if (samples > remaining) {
        samples = remaining;
    }

    // Convert 32-bit left-aligned INMP441 samples to 16-bit PCM
    for (size_t i = 0; i < samples; i++) {
        int16_t s = (int16_t)(micBuf[i] >> 16);
        if (s > -NOISE_GATE && s < NOISE_GATE) {
            s = 0;
        }
        audioBuffer[recordedSamples + i] = s;
    }

    recordedSamples += samples;

    // Safely stop storing if buffer is completely full
    if (recordedSamples >= maxSamples) {
        bufferFull = true;
        float maxSec = (float)maxSamples / SAMPLE_RATE;
        Serial.print("Buffer full! Max recording duration reached: ");
        Serial.print(maxSec, 1);
        Serial.println(" s. Release BOOT to play.");
    }
}

void playRecordedAudio() {
    if (recordedSamples == 0) {
        Serial.println("No audio recorded.");
        return;
    }

    // Start speaker I2S only after mic has completely stopped
    if (!startSpeakerI2S()) {
        showErrorScreen("Speaker I2S", "init failed");
        delay(2000);
        return;
    }

    // Update TFT only when actual speaker playback begins
    showPlayingScreen();
    Serial.println("PLAYING RECORDED AUDIO...");

    // Play stored samples from beginning to end in original order
    size_t played = 0;
    while (played < recordedSamples) {
        size_t remaining = recordedSamples - played;
        size_t count     = (remaining > CHUNK_LEN) ? CHUNK_LEN : remaining;
        i2sSpk.write((const void*)&audioBuffer[played], count * sizeof(int16_t));
        played += count;
    }

    // Stop speaker output cleanly
    stopSpeakerI2S();
}

// ============================================================
// setup() — initialize TFT, button, audio buffer, and test I2S
// ============================================================
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("========================================");
    Serial.println("  ESP32-S3 Voice Recorder");
    Serial.println("  Record First, Play After + TFT Status");
    Serial.println("========================================");

    // Configure BOOT button
    pinMode(BOOT_BTN, INPUT_PULLUP);

    // --- Initialize 1.8" ST7735 TFT (exact working setup) ---
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
    SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);

    // --- Allocate audio buffer ---
    if (!allocateAudioBuffer()) {
        showErrorScreen("Low Memory", "Buffer failed");
        while (true) { delay(1000); }
    }

    float maxSec = (float)maxSamples / SAMPLE_RATE;
    Serial.print("Audio buffer allocated in ");
    Serial.print(usedPsram ? "PSRAM" : "internal RAM");
    Serial.print(": ");
    Serial.print((maxSamples * sizeof(int16_t)) / 1024);
    Serial.print(" KB (max ");
    Serial.print(maxSec, 1);
    Serial.println(" s at 16 kHz mono 16-bit)");

    // --- Quick init check for microphone & speaker I2S ---
    if (!startMicI2S()) {
        showErrorScreen("Mic I2S", "init failed");
        while (true) { delay(1000); }
    }
    stopMicI2S();

    if (!startSpeakerI2S()) {
        showErrorScreen("Speaker I2S", "init failed");
        while (true) { delay(1000); }
    }
    stopSpeakerI2S();

    Serial.println("Microphone, speaker, and TFT initialized.");
    Serial.println("READY - Hold BOOT to record.");
    Serial.println();

    currentState = STATE_READY;
    showReadyScreen();
}

// ============================================================
// loop() — simple 4-state recorder state machine
// ============================================================
void loop() {
    switch (currentState) {

    // --- STATE 1: Wait for BOOT button press ---
    case STATE_READY:
        if (digitalRead(BOOT_BTN) == LOW) {
            delay(30);  // Simple debounce
            if (digitalRead(BOOT_BTN) == LOW) {
                recordedSamples = 0;
                bufferFull      = false;

                if (!startMicI2S()) {
                    showErrorScreen("Mic I2S", "start failed");
                    delay(2000);
                    showReadyScreen();
                    break;
                }

                currentState = STATE_RECORDING;
                showRecordingScreen();
                Serial.println("RECORDING...");
            }
        } else {
            delay(10);
        }
        break;

    // --- STATE 2: Record while BOOT is held (speaker is OFF/silent) ---
    case STATE_RECORDING:
        if (digitalRead(BOOT_BTN) == LOW) {
            recordOneChunk();
        } else {
            // BOOT released -> stop recording completely before playback
            stopMicI2S();

            float sec = (float)recordedSamples / SAMPLE_RATE;
            Serial.print("Recording stopped. Captured ");
            Serial.print(recordedSamples);
            Serial.print(" samples (");
            Serial.print(sec, 2);
            Serial.println(" s).");

            currentState = STATE_PLAYING;
        }
        break;

    // --- STATE 3: Play stored audio from start to finish ---
    case STATE_PLAYING:
        playRecordedAudio();
        currentState = STATE_COMPLETE;
        break;

    // --- STATE 4: Show completion message, then return to READY ---
    case STATE_COMPLETE:
        showCompleteScreen();
        Serial.println("PLAYBACK COMPLETE");
        Serial.println();
        delay(2000);

        // Wait if BOOT is still pressed before returning to READY
        while (digitalRead(BOOT_BTN) == LOW) {
            delay(10);
        }

        currentState = STATE_READY;
        showReadyScreen();
        Serial.println("READY - Hold BOOT to record.");
        break;
    }
}
