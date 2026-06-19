void setup() {
  pinMode(13, OUTPUT);      // D13: 내장 LED, 출력 모드
  pinMode(2, INPUT_PULLUP); // D2: 버튼 연결 예정, 내부 풀업 활성
}

void loop() {
  if (digitalRead(2) == LOW) { // 버튼 눌림 (풀업이라 LOW가 눌림)
    digitalWrite(13, HIGH);
  } else {
    digitalWrite(13, LOW);
  }
}
