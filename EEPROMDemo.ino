#include <EEPROM.h>

const int ADDR_BRIGHTNESS = 0;

void setup() {
  Serial.begin(9600);

  int savedBrightness;
  EEPROM.get(ADDR_BRIGHTNESS, savedBrightness);

  if (savedBrightness < 0 || savedBrightness > 255) {
    savedBrightness = 128; // 기본값
    EEPROM.put(ADDR_BRIGHTNESS, savedBrightness);
    Serial.println("EEPROM 초기화 완료");
  }

  Serial.print("저장된 밝기: ");
  Serial.println(savedBrightness);
}

void loop() {}
