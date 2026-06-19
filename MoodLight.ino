const int ldrPin = A0;
const int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightValue = analogRead(ldrPin);
  int brightness = map(lightValue, 0, 1023, 255, 0);
  analogWrite(ledPin, brightness);
  Serial.print("조도: ");
  Serial.print(lightValue);
  Serial.print("  밝기: ");
  Serial.println(brightness);
  delay(100);
}
