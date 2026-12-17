#include <Arduino.h>
#include "imu.h"
float ref=0,bias=0,angle=0; uint32_t previous=0; bool ready=false;
void setup() {
    Serial.begin(115200); Serial.println("Keep MPU6050 stationary during calibration.");
    ready=imuBegin() && calibrate(ref,bias); angle=ref; previous=micros();
    if(!ready) Serial.println("MPU6050 not responding");
}
void loop() {
    if(!ready){delay(1000);return;}
    ImuSample s; if(!imuRead(s)){Serial.println("I2C read error");delay(100);return;}
    uint32_t now=micros(); float dt=(now-previous)*1e-6f; previous=now;
    angle=estimatePitch(angle,s,bias,dt);
    Serial.printf("ax:%.3f,ay:%.3f,az:%.3f,gx:%.2f,gy:%.2f,gz:%.2f,pitch:%.2f\n",s.ax,s.ay,s.az,s.gx,s.gy,s.gz,angle);delay(20);
}
