#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

RTC_DS3231 rtc;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int buzzerPin = 8;
const int alarmBtn = 2;
const int snoozeBtn = 3;

int alarmHour = 7;
int alarmMinute = 0;
bool alarmActive = false;
bool alarmRinging = false;
unsigned long lastDisplayUpdate = 0;

volatile bool alarmBtnPressed = false;
volatile bool snoozeBtnPressed = false;

void onAlarmBtn() { alarmBtnPressed = true; }
void onSnoozeBtn() { snoozeBtnPressed = true; }

void setup() {
  Serial.begin(9600);
  Wire.begin();
  if (!rtc.begin()) { Serial.println("RTC 오류"); while (1); }
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
  pinMode(alarmBtn, INPUT_PULLUP);
  pinMode(snoozeBtn, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(alarmBtn), onAlarmBtn, FALLING);
  attachInterrupt(digitalPinToInterrupt(snoozeBtn), onSnoozeBtn, FALLING);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  if (alarmBtnPressed) {
    alarmBtnPressed = false;
    alarmMinute++;
    if (alarmMinute >= 60) { alarmMinute = 0; alarmHour = (alarmHour + 1) % 24; }
    alarmActive = true;
  }
  if (snoozeBtnPressed) {
    snoozeBtnPressed = false;
    alarmRinging = false;
    noTone(buzzerPin);
    alarmMinute += 5;
    if (alarmMinute >= 60) { alarmMinute -= 60; alarmHour = (alarmHour + 1) % 24; }
  }
  unsigned long now_ms = millis();
  if (now_ms - lastDisplayUpdate >= 1000) {
    lastDisplayUpdate = now_ms;
    DateTime now = rtc.now();
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0, 0);
    if (now.hour() < 10) display.print('0');
    display.print(now.hour());
    display.print(':');
    if (now.minute() < 10) display.print('0');
    display.print(now.minute());
    display.setTextSize(1);
    display.setCursor(0, 48);
    display.print("Alarm ");
    if (alarmActive) {
      if (alarmHour < 10) display.print('0');
      display.print(alarmHour);
      display.print(':');
      if (alarmMinute < 10) display.print('0');
      display.print(alarmMinute);
    } else {
      display.print("OFF");
    }
    display.display();
    if (alarmActive &&
        now.hour() == alarmHour && now.minute() == alarmMinute && now.second() == 0) {
      alarmRinging = true;
    }
  }
  if (alarmRinging) {
    tone(buzzerPin, 1000, 300);
    delay(400);
  }
}
