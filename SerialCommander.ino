const int ledPin = LED_BUILTIN;
bool blinking = false;
unsigned long lastToggle = 0;
const unsigned long blinkInterval = 500;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("명령어: on / off / blink");
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "on") {
      blinking = false;
      digitalWrite(ledPin, HIGH);
      Serial.println("LED 켜짐");
    } else if (cmd == "off") {
      blinking = false;
      digitalWrite(ledPin, LOW);
      Serial.println("LED 꺼짐");
    } else if (cmd == "blink") {
      blinking = true;
      Serial.println("깜빡이기 시작");
    } else {
      Serial.print("알 수 없는 명령: ");
      Serial.println(cmd);
    }
  }

  if (blinking && (millis() - lastToggle >= blinkInterval)) {
    lastToggle = millis();
    digitalWrite(ledPin, !digitalRead(ledPin));
  }
}
