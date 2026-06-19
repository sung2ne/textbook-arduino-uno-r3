const int buttonPin = 2;
const int ledPin = LED_BUILTIN;

volatile bool buttonPressed = false;
int pressCount = 0;

void onButtonPress() {
  buttonPressed = true;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), onButtonPress, FALLING);
}

void loop() {
  if (buttonPressed) {
    buttonPressed = false;
    pressCount++;
    digitalWrite(ledPin, !digitalRead(ledPin));
    Serial.print("누른 횟수: ");
    Serial.println(pressCount);
  }
}
