#include <EEPROM.h>

const int buttonPin = 2;
const int ledPin = 9;
const int ADDR_BRIGHTNESS = 0;
const int BRIGHTNESS_STEP = 50;
const unsigned long SAVE_DELAY = 3000;

int brightness = 0;
int savedBrightness = -1;
unsigned long lastChangeTime = 0;

volatile bool buttonPressed = false;

void onButton() {
  buttonPressed = true;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), onButton, FALLING);

  EEPROM.get(ADDR_BRIGHTNESS, brightness);
  if (brightness < 0 || brightness > 255) {
    brightness = 0;
  }
  savedBrightness = brightness;
  analogWrite(ledPin, brightness);
  Serial.print("복원된 밝기: ");
  Serial.println(brightness);
}

void loop() {
  if (buttonPressed) {
    buttonPressed = false;
    brightness += BRIGHTNESS_STEP;
    if (brightness > 255) brightness = 0;
    analogWrite(ledPin, brightness);
    lastChangeTime = millis();
    Serial.print("밝기: ");
    Serial.println(brightness);
  }

  if (brightness != savedBrightness &&
      millis() - lastChangeTime >= SAVE_DELAY) {
    EEPROM.put(ADDR_BRIGHTNESS, brightness);
    savedBrightness = brightness;
    Serial.println("EEPROM에 저장 완료");
  }
}
