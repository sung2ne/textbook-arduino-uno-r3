#include "Button.h"

Button btn(2);

void setup() {
  btn.begin();
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  btn.update();

  if (btn.wasPressed()) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    Serial.println("짧게 누름");
  }

  if (btn.isLongPressed()) {
    Serial.println("길게 누르는 중...");
  }
}
