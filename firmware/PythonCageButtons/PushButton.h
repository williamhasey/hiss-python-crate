#ifndef PUSHBUTTON_H
#define PUSHBUTTON_H

#include <Arduino.h>

class PushButton {
public:
    PushButton(uint8_t pin, unsigned long debounceMs);

    void begin();
    void update();

    //bool isPressed();
    bool wasPressed();
    bool wasReleased();

private:
    uint8_t _pin;
    unsigned long _debounceMs;
    unsigned long _lastChangeTime = 0;
    bool _lastState = false;
    bool _currentState = false;
    bool _lastRawState = false;
    bool _wasPressedFlag = false;
    bool _wasReleasedFlag = false;
};

#endif
