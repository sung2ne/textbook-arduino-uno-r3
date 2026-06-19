void setup() {
  DDRB |= (1 << PB5) | (1 << PB4);  // D13, D12 동시에 출력으로
}

void loop() {
  PORTB |= (1 << PB5) | (1 << PB4);   // D13, D12 동시 HIGH
  delay(500);
  PORTB &= ~((1 << PB5) | (1 << PB4)); // D13, D12 동시 LOW
  delay(500);
  PORTB ^= (1 << PB5);  // D13만 토글
  delay(200);
}
