#include <avr/sleep.h>
#include <avr/wdt.h>
#include <avr/interrupt.h>

volatile bool woke = false;

void setupWDT() {
  // WDT 리셋 플래그 클리어
  MCUSR &= ~(1 << WDRF);
  // 변경 가능 모드 진입 (4 사이클 이내에 다음 줄 실행)
  WDTCSR |= (1 << WDCE) | (1 << WDE);
  // 인터럽트 모드 + 8초 타임아웃 (WDP3=1, WDP0=1)
  WDTCSR = (1 << WDIE) | (1 << WDP3) | (1 << WDP0);
}

ISR(WDT_vect) {
  // 리셋 방지: WDIE 비트 재설정
  WDTCSR |= (1 << WDIE);
  woke = true;
}

void setup() {
  Serial.begin(9600);
  setupWDT();
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sei();
}

void loop() {
  // 첫 실행 또는 WDT 인터럽트 후 깨어난 경우
  if (woke) {
    woke = false;
    float temp = analogRead(A0) * (5.0 / 1024.0) * 100.0;
    Serial.print("온도: ");
    Serial.print(temp, 1);
    Serial.println(" °C");
    Serial.flush();
  }

  // 다시 슬립
  sleep_enable();
  sleep_cpu();
  // 여기서부터 깨어난 후 실행됨
  sleep_disable();
}
