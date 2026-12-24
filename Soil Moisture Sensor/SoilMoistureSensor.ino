
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define AOUT_PIN A1   //S2
#define THRESHOLD 100

const int RED_LED = 8;
const int GREEN_LED = 9;

LiquidCrystal_I2C lcd(0x27, 16, 2);

int readMoisture() {
  analogRead(AOUT_PIN);
  return analogRead(AOUT_PIN);
}

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  analogReference(INTERNAL);

  lcd.init();
  lcd.backlight();
}

void loop() {
  int value = readMoisture();

  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(value);
  lcd.print("     ");

  lcd.setCursor(0, 1);

  if (value < THRESHOLD) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    lcd.print("THE SOIL IS DRY ");
  }
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    lcd.print("THE SOIL IS WET ");
  }

  delay(500);
}
