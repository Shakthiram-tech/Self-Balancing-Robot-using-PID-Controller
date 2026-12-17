#include <Arduino.h>
#include "motors.h"
// Reconstructed diagnostic: 1500 us pulse half-period; mirrored DIR signals.
void setup() { motorPins(); Serial.begin(115200); Serial.println("Lift wheels; send t to start dual motor test."); }
void loop() {
    if(!Serial.available() || Serial.read()!='t') return;
    digitalWrite(cfg::EN,LOW);
    for(int dir=0;dir<2;++dir){
        setDirection(dir==0); delay(2); uint32_t start=millis();
        while(millis()-start<3000) pulseBoth(1500);
        delay(1000);
    }
    digitalWrite(cfg::EN,HIGH); Serial.println("Test sequence ended.");
}
