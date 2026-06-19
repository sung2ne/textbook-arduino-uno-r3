#include "Button.h"

Button::Button(int pin)
  : _pin(pin), _currentState(true), _lastState(true),
    _wasPressed(false), _pressStart(0),
    _debounceTime(50), _longPressTime(2000) {}

void Button::begin() {
  pinMode(_pin, INPUT_PULLUP);
}

void Button::update() {
  bool reading = digitalRead(_pin);
  _wasPressed = false;

  if (reading != _lastState) {
    _lastState = reading;
    if (reading == LOW) {
      _pressStart = millis();
    } else {
      if (millis() - _pressStart >= _debounceTime) {
        _wasPressed = true;
      }
    }
  }
  _currentState = reading;
}

bool Button::isPressed() {
  return _currentState == LOW;
}

bool Button::wasPressed() {
  return _wasPressed;
}

bool Button::isLongPressed() {
  return _currentState == LOW && (millis() - _pressStart >= _longPressTime);
}
