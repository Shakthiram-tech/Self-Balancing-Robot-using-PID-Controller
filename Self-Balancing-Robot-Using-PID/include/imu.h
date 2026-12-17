#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "config.h"

struct ImuSample { float ax, ay, az, gx, gy, gz; };
inline bool imuWrite(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(cfg::MPU_ADDRESS); Wire.write(reg); Wire.write(val);
    return Wire.endTransmission() == 0;
}
inline bool imuRead(ImuSample &s) {
    Wire.beginTransmission(cfg::MPU_ADDRESS); Wire.write(0x3B);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom((uint8_t)cfg::MPU_ADDRESS, (uint8_t)14) != 14) return false;
    int16_t v[7];
    for (int i=0; i<7; ++i) {
        uint16_t h = (uint8_t)Wire.read();
        v[i] = (int16_t)((h << 8) | (uint8_t)Wire.read());
    }
    s = {v[0]/16384.0f, v[1]/16384.0f, v[2]/16384.0f,
         v[4]/131.0f, v[5]/131.0f, v[6]/131.0f};
    return true;
}
inline bool imuBegin() {
    Wire.begin(cfg::SDA_PIN, cfg::SCL_PIN); Wire.setClock(400000);
    pinMode(cfg::INT_PIN, INPUT); // polling is used; interrupt is not required
    if (!imuWrite(0x6B, 0x00)) return false;
    delay(100);
    return imuWrite(0x1B, 0x00) && imuWrite(0x1C, 0x00) && imuWrite(0x1A, 0x04);
}
// Example mounting: pitch = atan2(ax, az); matching angular rate = -gy.
// Confirm axes/sign on the actual chassis. Keep it upright during calibration.
inline float accelPitch(const ImuSample &s) { return atan2f(s.ax,s.az)*180.0f/PI; }
inline float pitchRate(const ImuSample &s) { return -s.gy; }
inline bool calibrate(float &reference, float &bias) {
    float sumA=0, sumZ=0, sumG=0;
    for (int i=0; i<1000; ++i) {
        ImuSample s; if (!imuRead(s)) return false;
        sumA+=s.ax; sumZ+=s.az; sumG+=pitchRate(s); delay(5);
    }
    reference=atan2f(sumA,sumZ)*180.0f/PI; bias=sumG/1000.0f;
    return true;
}
inline float wrapAngle(float a) {
    while(a > 180.0f) a -= 360.0f;
    while(a < -180.0f) a += 360.0f;
    return a;
}
inline float estimatePitch(float prev, const ImuSample &s, float bias, float dt) {
    float predicted=wrapAngle(prev+(pitchRate(s)-bias)*dt);
    return wrapAngle(predicted+(1.0f-cfg::ALPHA)*wrapAngle(accelPitch(s)-predicted));
}
