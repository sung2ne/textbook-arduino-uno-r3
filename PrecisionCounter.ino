const int buttonPin = 2;
const int ledPin = LED_BUILTIN;

volatile int pressCount = 0;
unsigned long previousMillis = 0;
const unsigned long reportInterval = 5000;

void onButtonPress() {
  pressCount++;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), onButtonPress, FALLING);
  Serial.println("카운터 시작. 5초마다 결과가 출력됩니다.");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= reportInterval) {
    previousMillis = currentMillis;
    int count = pressCount;
    pressCount = 0;

    Serial.print("5초간 누른 횟수: ");
    Serial.print(count);
    Serial.println("회");

    digitalWrite(ledPin, count > 0 ? HIGH : LOW);
  }
}
