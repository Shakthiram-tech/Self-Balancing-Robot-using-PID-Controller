#pragma once
#include <Arduino.h>

namespace cfg {
constexpr uint8_t SDA_PIN = 21, SCL_PIN = 22, INT_PIN = 19;
constexpr uint8_t STEP1 = 26, DIR1 = 27, STEP2 = 33, DIR2 = 32, EN = 25;
constexpr uint8_t MPU_ADDRESS = 0x68;
// Reference defaults, NOT measured or tuned project parameters.
constexpr float KP = 0.0f, KI = 0.0f, KD = 0.0f; // steps/s per degree-based PID units
constexpr bool GAINS_CONFIGURED = false; // set true only after supervised tuning
constexpr float ALPHA = 0.98f;
constexpr uint32_t CONTROL_US = 5000;
constexpr float MAX_RATE = 800.0f; // steps/s, example limit
constexpr float MAX_TILT = 25.0f; // degrees, example safety threshold
constexpr float ARM_TILT = 5.0f;
constexpr float INTEGRAL_LIMIT = 100.0f;
constexpr int CORRECTION_SIGN = 1; // verify with wheels raised before arming
constexpr uint32_t PULSE_US = 4, DIR_SETUP_US = 5;
}
