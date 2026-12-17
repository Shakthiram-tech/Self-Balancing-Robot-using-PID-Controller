#pragma once
#include <Arduino.h>
#include "config.h"
inline void motorPins() {
    pinMode(cfg::EN,OUTPUT); digitalWrite(cfg::EN,HIGH);
    pinMode(cfg::STEP1,OUTPUT); pinMode(cfg::STEP2,OUTPUT);
    pinMode(cfg::DIR1,OUTPUT); pinMode(cfg::DIR2,OUTPUT);
    digitalWrite(cfg::STEP1,LOW); digitalWrite(cfg::STEP2,LOW);
    digitalWrite(cfg::DIR1,LOW); digitalWrite(cfg::DIR2,HIGH);
}
inline void setDirection(bool forward) {
    digitalWrite(cfg::DIR1,forward?HIGH:LOW);
    digitalWrite(cfg::DIR2,forward?LOW:HIGH); // mirrored motor mounting
}
inline void pulseBoth(uint32_t halfDelay) {
    digitalWrite(cfg::STEP1,HIGH); digitalWrite(cfg::STEP2,HIGH);
    delayMicroseconds(halfDelay);
    digitalWrite(cfg::STEP1,LOW); digitalWrite(cfg::STEP2,LOW);
    delayMicroseconds(halfDelay);
}
