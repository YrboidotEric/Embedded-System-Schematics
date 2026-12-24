// BrushlessMotor.ino
// Push button HIGH -> servo rotates counterclockwise, green LED ON
// Push button LOW  -> servo rotates clockwise, red LED ON
// LCD shows the direction and the angle in real time

#include <LiquidCrystal.h>
#include <Servo.h>

const int buttonPin = 1;   // push button (10k pull-down) -> D1
const int redPin    = 8;   // Relay IN1 -> red LED   (clockwise)
const int greenPin  = 9;   // Relay IN4 -> green LED (counterclockwise)
const int servoPin  = 0;   // Servo control -> D0

#define ON  LOW            // relay module is active-LOW
#define OFF HIGH

const int CCW_ANGLE = 0;   // model shows -90
const int CW_ANGLE  = 180; // model shows +90
const int STEP_DELAY = 15; // speed: ms per degree

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);   // RS, E, D4, D5, D6, D7
Servo motor;

int angle = 90;            // start at center (model shows 0)
int lastButton = -1;
bool moving = false;

void showAngle() {
  int displayAngle = angle - 90;       // match the servo's -90..+90 display
  lcd.setCursor(0, 1);
  lcd.print(moving ? "Moving  A:" : "Stopped A:");
  if (displayAngle > 0) lcd.print("+");
  lcd.print(displayAngle);
  lcd.print("   ");                    // clear leftover digits
}

void setup() {
  // No Serial: D0 and D1 are used by the servo and button
  digitalWrite(redPin, OFF);
  digitalWrite(greenPin, OFF);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buttonPin, INPUT);

  lcd.begin(16, 2);
  lcd.print("Motor Direction");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1000);
  lcd.clear();
}

void loop() {
  int button = digitalRead(buttonPin);
  int target = (button == HIGH) ? CCW_ANGLE : CW_ANGLE;

  if (button != lastButton) {          // direction changed
    lastButton = button;

    lcd.setCursor(0, 0);
    if (button == HIGH) {
      digitalWrite(redPin, OFF);
      digitalWrite(greenPin, ON);
      lcd.print("Dir: CCW (GREEN)");
    } else {
      digitalWrite(greenPin, OFF);
      digitalWrite(redPin, ON);
      lcd.print("Dir: CW  (RED)  ");
    }
  }

  if (angle != target) {               // rotate one degree toward the target
    if (!motor.attached()) {
      motor.write(angle);
      motor.attach(servoPin, 1000, 2000);
    }
    moving = true;
    angle += (target > angle) ? 1 : -1;
    motor.write(angle);
    showAngle();
    delay(STEP_DELAY);
  } else if (moving) {                 // reached the end
    moving = false;
    delay(300);
    motor.detach();                    // stop pulses -> no flicker
    showAngle();
  }

  delay(5);
}