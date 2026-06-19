#include "MathHelper.h"

void setup() {
  Serial.begin(9600);
  int result = clampValue(300, 0, 255);
  Serial.println(result); // 255 출력
}

void loop() {}
