#include <avr/sleep.h>
#include <avr/wdt.h>

volatile bool woke = false;

ISR(WDT_vect) {
  WDTCSR |= (1 << WDIE);  // 리셋 방지 — 다음 WDT 인터럽트를 위해 비트 재설정
  woke = true;
}

void setup() {
  Serial.begin(9600);
  MCUSR &= ~(1 << WDRF);                      // 이전 WDT 리셋 플래그 클리어
  WDTCSR |= (1 << WDCE) | (1 << WDE);         // 변경 가능 모드 진입
  WDTCSR  = (1 << WDIE) | (1 << WDP3) | (1 << WDP0);  // 인터럽트 모드, 8초
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
}

void loop() {
  woke = false;
  sleep_enable();
  sleep_cpu();
  sleep_disable();    // 여기서부터 깨어남
  if (woke) {
    Serial.println("WDT로 깨어났습니다.");
  }
}
