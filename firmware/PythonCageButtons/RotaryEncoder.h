#ifndef ROTARY_ENCODER_H
#define ROTARY_ENCODER_H

#include <Arduino.h>

class RotaryEncoder {
public:
    RotaryEncoder(uint8_t pinA, uint8_t pinB, unsigned long debounceMillis = 10);

    void begin();
    void update(); // call from ISR
    long getPosition();
    void resetPosition();
    int getDirection(); // 1 = CW, -1 = CCW, 0 = no new movement

private:
    uint8_t _pinA, _pinB;
    volatile long _position;
    volatile long _absolutePosition;
    volatile int _delta = 0;
    //debounce
    volatile int8_t _direction; // new direction info
    volatile int8_t _lastEncoded;
    volatile unsigned long _lastUpdateTime;
    unsigned long _debounceMillis;

};

#endif