#ifndef BLINKER_H
#define BLINKER_H

#include <Arduino.h>

class Blinker {
public:
  Blinker(int pin, unsigned long interval);
  void begin();
  void update();
private:
  int _pin;
  unsigned long _interval;
  unsigned long _previousMillis;
  bool _state;
};

#endif
