// Hardware configuration for the power distribution board (Arduino Nano).
#pragma once
#include <Arduino.h>

// Rotary encoder. CLK and DT must stay on the interrupt pins D2/D3.
constexpr uint8_t PIN_ENC_CLK = 2;
constexpr uint8_t PIN_ENC_DT  = 3;
constexpr uint8_t PIN_ENC_SW  = 4;

// Output channels (transistor high-side switches).
// Each driver needs its own pull-down/pull-up so the channel stays off while
// the Nano is in reset and its pins are floating.
constexpr uint8_t CHANNEL_PINS[] = {5, 6, 7, 8};
constexpr uint8_t CHANNEL_COUNT = sizeof(CHANNEL_PINS);
constexpr uint8_t CHANNEL_ON_LEVEL = HIGH;  // LOW if the driver stage is inverting

// I2C 16x2 LCD (SDA = A4, SCL = A5).
constexpr uint8_t LCD_ADDRESS = 0x27;

// ACS712-05B on A0, measuring DC. AREF is wired to 5 V externally.
constexpr uint8_t PIN_CURRENT = A0;
constexpr float ADC_REF_VOLTS = 5.0f;
constexpr float SENSOR_VOLTS_PER_AMP = 0.185f;  // 20 A: 0.100, 30 A: 0.066
constexpr float CURRENT_DEADBAND_AMPS = 0.015f;  // smaller readings show as 0.00

// Menu returns to the home screen after this much inactivity.
constexpr unsigned long MENU_TIMEOUT_MS = 10000;
