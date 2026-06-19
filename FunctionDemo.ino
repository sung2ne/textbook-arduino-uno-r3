void blinkLED(int times, int interval) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(interval);
    digitalWrite(LED_BUILTIN, LOW);
    delay(interval);
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  blinkLED(3, 300);  // 3번, 300ms 간격
  delay(1000);
  blinkLED(5, 100);  // 5번, 100ms 간격
  delay(1000);
}
