void setup() {
  Serial.begin(9600);
  Serial.println("준비 완료. 문자를 입력하세요.");
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    Serial.print("받은 문자: ");
    Serial.println(c);
  }
}
