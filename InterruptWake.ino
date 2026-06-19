#include <avr/sleep.h>

volatile bool woke = false;

void onWake() {
  woke = true;
}

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
}

void loop() {
  woke = false;
  attachInterrupt(digitalPinToInterrupt(2), onWake, FALLING);
  sleep_enable();
  sleep_cpu();
  sleep_disable();
  detachInterrupt(digitalPinToInterrupt(2));  // 깨어난 후 인터럽트 해제
  if (woke) {
    Serial.println("D2 인터럽트로 깨어났습니다.");
  }
}
