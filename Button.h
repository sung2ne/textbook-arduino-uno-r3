#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

class Button {
public:
  Button(int pin);
  void begin();
  void update();
  bool isPressed();
  bool wasPressed();
  bool isLongPressed();
private:
  int _pin;
  bool _currentState;
  bool _lastState;
  bool _wasPressed;
  unsigned long _pressStart;
  unsigned long _debounceTime;
  unsigned long _longPressTime;
};

#endif
