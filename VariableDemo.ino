byte ledPin = 13;
int delayTime = 1000;
bool isOn = false;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  isOn = !isOn;
  digitalWrite(ledPin, isOn ? HIGH : LOW);
  delay(delayTime);
}
