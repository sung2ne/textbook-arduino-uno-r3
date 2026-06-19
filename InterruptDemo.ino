const int buttonPin = 2;
const int ledPin = LED_BUILTIN;

volatile bool ledState = false;

void toggleLED() {
  ledState = !ledState;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), toggleLED, FALLING);
}

void loop() {
  digitalWrite(ledPin, ledState);
}
