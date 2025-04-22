#include "RotaryEncoder.h"

RotaryEncoder::RotaryEncoder(uint8_t pinA, uint8_t pinB, unsigned long debounceMillis)
    : _pinA(pinA), _pinB(pinB), _position(0), _lastEncoded(0), _absolutePosition(0),
      _direction(0), _lastUpdateTime(0), _debounceMillis(debounceMillis) {}

void RotaryEncoder::begin() {
    pinMode(_pinA, INPUT_PULLUP);
    pinMode(_pinB, INPUT_PULLUP);

    int encoded = (digitalRead(_pinA) << 1) | digitalRead(_pinB);
    _lastEncoded = encoded;
}

void RotaryEncoder::update() {
    unsigned long now = millis();
    if (now - _lastUpdateTime < _debounceMillis) return;
    _lastUpdateTime = now;

    int MSB = digitalRead(_pinA);
    int LSB = digitalRead(_pinB);
    int encoded = (MSB << 1) | LSB;
    int sum = (_lastEncoded << 2) | encoded;

    switch (sum) {
        case 0b1101: case 0b0100: case 0b0010: case 0b1011:
            _delta++;
            break;
        case 0b1110: case 0b0111: case 0b0001: case 0b1000:
            _delta--;
            break;
    }

    _lastEncoded = encoded;

    // Commit a clean step when returning to 00
    if (encoded == 0b00) {
        if (_delta != 0) {
            // Clamp to ±1 to avoid multi-step jumps
            int step = (_delta > 0) ? 1 : -1;
            _position += step;
            _direction = step;
            _delta = 0;
        } else {
            _direction = 0;
        }
    }
}


long RotaryEncoder::getPosition() {
    return _position;
}

void RotaryEncoder::resetPosition() {
    _position = 0;
}

int RotaryEncoder::getDirection() {
    int dir = _direction;
    _direction = 0; // consume direction event
    return dir;
}