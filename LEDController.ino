const int buttonPin = 2;
int leds[] = {4, 5, 6, 7};
int numLeds = sizeof(leds) / sizeof(leds[0]);
int currentLed = 0;

int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
  }
  digitalWrite(leds[currentLed], HIGH);
}

void loop() {
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading == LOW && lastButtonState == HIGH) {
      digitalWrite(leds[currentLed], LOW);
      currentLed = (currentLed + 1) % numLeds;
      digitalWrite(leds[currentLed], HIGH);
    }
  }

  lastButtonState = reading;
}
