#include <Arduino.h>
#include "motors.h"
// Shared EN enables both drivers; lift both wheels and check current limits.
void setup() { motorPins(); Serial.begin(115200); Serial.println("Send t to test motor 1."); }
void loop() {
    if(!Serial.available() || Serial.read()!='t') return;
    digitalWrite(cfg::EN,LOW);
    for(int dir=0;dir<2;++dir) {
        digitalWrite(cfg::DIR1,dir?HIGH:LOW); delay(2);
        for(int i=0;i<200;++i){digitalWrite(cfg::STEP1,HIGH);delayMicroseconds(2000);digitalWrite(cfg::STEP1,LOW);delayMicroseconds(2000);}
        delay(1000);
    }
    digitalWrite(cfg::EN,HIGH); Serial.println("Test sequence ended.");
}
