#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(9600);
  Serial.println("I2C 주소 스캔 시작...");

  int deviceCount = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("장치 발견: 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      deviceCount++;
    }
  }

  if (deviceCount == 0) {
    Serial.println("장치를 찾지 못했습니다.");
  } else {
    Serial.print("총 ");
    Serial.print(deviceCount);
    Serial.println("개 장치 발견.");
  }
}

void loop() {}
