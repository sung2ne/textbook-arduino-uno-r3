#include <avr/pgmspace.h>

const PROGMEM byte ledPattern[] = {1, 3, 7, 15, 31, 63, 127, 255};
const byte patternSize = sizeof(ledPattern);

void setup() {
  Serial.begin(9600);
  Serial.print(F("밝기 패턴: "));   // F() 매크로 — 이 문자열도 Flash에서 직접 출력됨
  for (byte i = 0; i < patternSize; i++) {
    byte val = pgm_read_byte(&ledPattern[i]);
    Serial.print(val);
    if (i < patternSize - 1) Serial.print(F(", "));
  }
  Serial.println();
}

void loop() {}
