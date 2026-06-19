#include "Blinker.h"

Blinker led(LED_BUILTIN, 500);

void setup() {
  led.begin();
}

void loop() {
  led.update();
}
