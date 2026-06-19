#include "Blinker.h"

Blinker::Blinker(int pin, unsigned long interval)
  : _pin(pin), _interval(interval), _previousMillis(0), _state(false) {}

void Blinker::begin() {
  pinMode(_pin, OUTPUT);
}

void Blinker::update() {
  unsigned long now = millis();
  if (now - _previousMillis >= _interval) {
    _previousMillis = now;
    _state = !_state;
    digitalWrite(_pin, _state);
  }
}
