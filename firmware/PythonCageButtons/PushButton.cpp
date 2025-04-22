#include "PushButton.h"

PushButton::PushButton(uint8_t pin, unsigned long debounceMs)
    : _pin(pin), _debounceMs(debounceMs) {}

void PushButton::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _currentState = !digitalRead(_pin);
    _lastState = _currentState;
    _lastChangeTime = millis();
}

void PushButton::update() {
    bool rawState = !digitalRead(_pin); // active low
    unsigned long now = millis();

    // If raw state has changed from the last check
    if (rawState != _currentState) {
        if (rawState != _lastRawState) {
            _lastRawState = rawState;
            _lastChangeTime = now;
        }

        if (now - _lastChangeTime >= _debounceMs) {
            // Update states
            _lastState = _currentState;
            _currentState = rawState;

            // Set edge flags
            if (_currentState && !_lastState) {
                _wasPressedFlag = true;
            }
            if (!_currentState && _lastState) {
                _wasReleasedFlag = true;
            }
        }
    } else {
        _lastRawState = rawState;
    }
}

// bool PushButton::isPressed() {
//     //true if current state and last state are both pressed
//     //signifies being held down
//     return _currentState && _lastState;

// }

bool PushButton::wasPressed() {
    if (_wasPressedFlag) {
        _wasPressedFlag = false;
        return true;
    }
    return false;
}

bool PushButton::wasReleased() {
    if (_wasReleasedFlag) {
        _wasReleasedFlag = false;
        return true;
    }
    return false;
}