#ifndef TUNER_CONFIG_H
#define TUNER_CONFIG_H

#include <Arduino.h>

// --- Pins ---
// Existing Hardware
#define LED_PIN 15 // DIN (NeoPixel)
#define I2S_WS 25  // LRCL
#define I2S_SD 33  // DOUT
#define I2S_SCK 32 // BCLK
#define I2S_PORT I2S_NUM_0
#define MOTOR_PIN_CW 26  // IN1
#define MOTOR_PIN_CCW 27 // IN2
// --- Encoder ---
#define ENC_PIN_A 13
#define ENC_PIN_B 14
// New UI Hardware
// TFT Display (VSPI Default - Configure in User_Setup.h of TFT_eSPI library)
// CS: 5, DC: 2, RST: 4, MOSI: 23, SCLK: 18




// --- Constants ---
#define LED_COUNT 16 
#define BLOCK_SIZE 3200
const float SAMPLE_RATE = 16000.0f;
const float PI_VAL = 3.14159265358979323846f;

// --- Tuning ---
const float TARGET_FREQ_A = 110.00f;
const float TOLERANCE_HZ = 0.25f;
const float NOISE_THRESHOLD = 200.0f;

// --- Signal & Tuning Limits ---
const float HUM_NOISE_THRESHOLD_GUITAR = 150000.0f;
const float HUM_NOISE_THRESHOLD_UKULELE =150000.0f;
const float FREQ_CENTS_OUT_OF_RANGE = 300.0f; // הסטייה המקסימלית המותרת ב-Cents--
const float FREQ_CENTS_TOLERANCE = 8.0f; // The "Radius" for a tuned string (Software Deadband)


// --- Motor Limits ---
const int MOTOR_MIN_TICKS = 3;   // תנועה מינימלית למניעת רעידות מנוע
const int MOTOR_MAX_TICKS = 800; // תנועה מקסימלית למניעת קריעת מיתר


// --- Motor ---
const int MOTOR_MIN_PWM = 160;
const float MS_PER_HZ = 100.0f;
const float PID_KP = 2.5f;
const float PID_KI = 0.05f;
const float PID_KD = 0.5f;
const int PID_MAX_PWM = 200;



#define TFT_BG_COLOR        TFT_BLACK
#define TFT_TEXT_COLOR      TFT_WHITE
#define TFT_ACCENT_COLOR    TFT_CYAN
#define TFT_SUCCESS_COLOR   TFT_GREEN
#define TFT_ERROR_COLOR     TFT_RED
#define TFT_GREY            TFT_DARKGREY
#endif