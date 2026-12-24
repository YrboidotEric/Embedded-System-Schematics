#include <LiquidCrystal.h>

const int PIR_PIN = 8;
const int LED_RED = 6, LED_GREEN = 7;
const int RS = 0, E = 1, D4 = 2, D5 = 3, D6 = 4, D7 = 5;

LiquidCrystal lcd(RS, E, D4, D5, D6, D7);

int lastState = -1;

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);

  lcd.begin(16, 2);
}

void loop() {
  int motion = digitalRead(PIR_PIN);

  if (motion != lastState) {
    lastState = motion;
    lcd.clear();
    lcd.setCursor(0, 0);

    if (motion == HIGH) {
      lcd.print("MOTION DETECTED!");
      digitalWrite(LED_RED, HIGH);
      digitalWrite(LED_GREEN, LOW);
    } else {
      lcd.print("NOTHING DETECTED");
      digitalWrite(LED_RED, LOW);
      digitalWrite(LED_GREEN, HIGH);
    }
  }

  delay(10);
}