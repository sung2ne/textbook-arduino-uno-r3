const int tempPin = A0;
const int lightPin = A1;
const int ledPin = 9;
const unsigned long LOG_INTERVAL = 10000;

unsigned long lastLog = 0;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  Serial.println("환경 모니터링 시작");
}

void loop() {
  int lightRaw = analogRead(lightPin);
  int brightness = map(lightRaw, 0, 1023, 255, 0);
  analogWrite(ledPin, brightness);

  unsigned long now = millis();
  if (now - lastLog >= LOG_INTERVAL) {
    lastLog = now;
    float temp = analogRead(tempPin) * (5.0 / 1024.0) * 100.0;
    Serial.print("온도: ");
    Serial.print(temp, 1);
    Serial.print("°C  조도: ");
    Serial.println(lightRaw);
  }
}
