// Reference firmware reconstructed from the documented project architecture.
// No calibrated PID gains are supplied. Motors remain disabled by default.
#include <Arduino.h>
#include "config.h"
#include "imu.h"
#include "motors.h"

float angle=0, ref=0, bias=0, integral=0, previousError=0, command=0;
bool ready=false, armed=false, pulseHigh=false, direction=false;
uint32_t lastControl=0,lastPrint=0,lastRise=0,edgeTime=0,dirTime=0;

void disarm() {
    digitalWrite(cfg::EN,HIGH);
    digitalWrite(cfg::STEP1,LOW); digitalWrite(cfg::STEP2,LOW);
    armed=false; pulseHigh=false; command=0; integral=0;
}
void serviceSteps() {
    uint32_t now=micros();
    if (!armed) return;
    if (pulseHigh) {
        if (now-edgeTime>=cfg::PULSE_US) {
            digitalWrite(cfg::STEP1,LOW); digitalWrite(cfg::STEP2,LOW);
            pulseHigh=false; edgeTime=now;
        }
        return;
    }
    if (fabsf(command)<1.0f) return;
    bool requested=command>0;
    if (requested!=direction) {
        if(now-edgeTime<cfg::DIR_SETUP_US) return;
        setDirection(requested); direction=requested; dirTime=now; return;
    }
    uint32_t interval=(uint32_t)(1000000.0f/fabsf(command));
    if(now-lastRise>=interval && now-dirTime>=cfg::DIR_SETUP_US && now-edgeTime>=cfg::PULSE_US) {
        digitalWrite(cfg::STEP1,HIGH); digitalWrite(cfg::STEP2,HIGH);
        pulseHigh=true; lastRise=edgeTime=now;
    }
}
void setup() {
    motorPins(); Serial.begin(115200);
    Serial.println("Hold chassis upright and stationary for calibration.");
    ready=imuBegin() && calibrate(ref,bias);
    angle=ref; lastControl=lastPrint=micros();
    if (!ready) Serial.println("IMU unavailable; motors disabled.");
    else Serial.println("Sensor ready. Send a to arm (configured gains only), x to disarm.");
}
void loop() {
    serviceSteps();
    while(Serial.available()) {
        char c=(char)Serial.read();
        if(c=='x') disarm();
        if(c=='a' && ready && !armed && cfg::GAINS_CONFIGURED &&
           (cfg::KP!=0 || cfg::KI!=0 || cfg::KD!=0) && fabsf(wrapAngle(angle-ref))<=cfg::ARM_TILT) {
            integral=0; previousError=wrapAngle(ref-angle); command=0;
            lastRise=edgeTime=dirTime=micros(); armed=true; digitalWrite(cfg::EN,LOW);
        }
    }
    if(!ready) { delay(1); return; }
    uint32_t now=micros();
    if(now-lastControl>=cfg::CONTROL_US) {
        float dt=(now-lastControl)*1e-6f; lastControl=now;
        if(dt>0.05f) disarm();
        ImuSample s;
        if(!imuRead(s)) { disarm(); ready=false; Serial.println("Sensor read error; disarmed."); return; }
        angle=estimatePitch(angle,s,bias,dt);
        float error=wrapAngle(ref-angle);
        if(!isfinite(angle) || fabsf(error)>cfg::MAX_TILT) disarm();
        if(armed) {
            float nextI=constrain(integral+error*dt,-cfg::INTEGRAL_LIMIT,cfg::INTEGRAL_LIMIT);
            float derivative=(error-previousError)/dt;
            float u=cfg::KP*error+cfg::KI*nextI+cfg::KD*derivative;
            // Conditional integration: avoid increasing actuator saturation.
            if(fabsf(u)<=cfg::MAX_RATE || u*(nextI-integral)*cfg::KI<0) integral=nextI;
            u=cfg::KP*error+cfg::KI*integral+cfg::KD*derivative;
            if(!isfinite(u)) disarm();
            else command=cfg::CORRECTION_SIGN*constrain(u,-cfg::MAX_RATE,cfg::MAX_RATE);
            previousError=error;
        }
    }
    if(now-lastPrint>=100000 && !pulseHigh && Serial.availableForWrite()>=60) {
        lastPrint=now;
        Serial.printf("pitch:%.2f,reference:%.2f,rate:%.1f,armed:%d\n",angle,ref,command,armed);
    }
    serviceSteps();
}
