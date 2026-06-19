void setup() {
  DDRB |= (1 << PB5);  // D13을 출력으로 설정 (pinMode(13, OUTPUT) 와 같음)
}

void loop() {
  PORTB |= (1 << PB5);    // D13 HIGH (digitalWrite(13, HIGH) 와 같음)
  delay(500);
  PORTB &= ~(1 << PB5);   // D13 LOW
  delay(500);
}
