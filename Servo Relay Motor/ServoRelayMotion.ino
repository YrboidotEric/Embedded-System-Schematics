// ServoRelayMotion.ino
// Startup   -> LEDs/relay OFF, servo at 90 (unlocked)
// Motion    -> relay ON -> servo rotates counterclockwise (lock) -> status LED ON
// No motion -> status LED OFF -> servo returns to 90 (unlock) -> relay OFF
// Servo: TEP DS3218 (500-2500 us = 0-180 deg, starts at 90)

#include <LiquidCrystal.h>
#include <Servo.h>

const int pirPin   = 1;    // PIR OUT     -> D1
const int relayPin = 0;    // Relay IN4   -> D0
const int ledPin   = 8;    // Status LED  -> D8
const int servoPin = 9;    // Servo SIG   -> D9

#define RELAY_ON  LOW      // relay module is active-LOW
#define RELAY_OFF HIGH

const int UNLOCK_ANGLE = 90;   // matches the servo's START property (90)
const int LOCK_ANGLE   = 0;    // counterclockwise (change to 180 if it turns the wrong way)

const int SERVO_MIN_US = 500;  // DS3218 range from the TEP README
const int SERVO_MAX_US = 2500;

const bool SMOOTH_MOVE = true;           // false = jump straight to the angle
const int  STEP_DELAY  = 15;             // smooth speed (ms per degree)
const unsigned long MOVE_WAIT = 1000;    // wait time when jumping

const unsigned long HOLD_TIME   = 1000;  // stay "detected" 3 s after the last motion
const unsigned long WARMUP_TIME = 5000;  // ignore PIR for 5 s after power-up
const unsigned long MIN_PULSE   = 200;   // motion must stay HIGH at least 0.2 s

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);     // RS, E, D4, D5, D6, D7
Servo lockServo;

int lastState = LOW;
int angle = UNLOCK_ANGLE;
unsigned long lastMotionTime = 0;
unsigned long highSince = 0;
unsigned long warmupEnd = 0;

int readMotion() {
  if (millis() < warmupEnd) return LOW;          // sensor still warming up

  if (digitalRead(pirPin) == HIGH) {
    if (highSince == 0) highSince = millis();
    if (millis() - highSince >= MIN_PULSE) {
      lastMotionTime = millis();                 // real motion, not a glitch
    }
  } else {
    highSince = 0;
  }

  if (lastMotionTime != 0 && millis() - lastMotionTime < HOLD_TIME) {
    return HIGH;
  }
  return LOW;
}

void waitTracking(unsigned long ms) {            // delay that keeps tracking the PIR
  unsigned long start = millis();
  while (millis() - start < ms) {
    readMotion();
    delay(10);
  }
}

void moveServo(int target) {
  lockServo.write(angle);                        // start from the current position
  lockServo.attach(servoPin, SERVO_MIN_US, SERVO_MAX_US);

  if (SMOOTH_MOVE) {                             // rotate slowly, one degree at a time
    int step = (target > angle) ? 1 : -1;
    while (angle != target) {
      angle += step;
      lockServo.write(angle);
      readMotion();
      delay(STEP_DELAY);
    }
    waitTracking(300);                           // let it settle
  } else {                                       // single command, then wait
    angle = target;
    lockServo.write(angle);
    waitTracking(MOVE_WAIT);
  }

  lockServo.detach();                            // stop pulses; gears hold the horn
}

void showStatus(int motion) {
  int displayAngle = angle - 90;                 // match MOTOR-PWMSERVO (-90 to +90)

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(motion == HIGH ? "Motion: DETECTED" : "Motion: NONE");
  lcd.setCursor(0, 1);
  lcd.print(motion == HIGH ? "LOCKED" : "UNLOCKED");
  lcd.setCursor(9, 1);
  lcd.print("A:");
  if (displayAngle > 0) lcd.print("+");          // show + sign like the servo
  lcd.print(displayAngle);
}

void setup() {
  // No Serial: D0 and D1 are used by the relay and PIR
  digitalWrite(relayPin, RELAY_OFF);             // relay OFF during startup
  pinMode(relayPin, OUTPUT);
  digitalWrite(ledPin, LOW);                     // LED OFF during startup
  pinMode(ledPin, OUTPUT);
  pinMode(pirPin, INPUT);

  warmupEnd = millis() + WARMUP_TIME;

  lcd.begin(16, 2);
  lcd.print("Servo Lock Sys");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  while (millis() < warmupEnd) delay(10);        // PIR warm-up first
  lastMotionTime = 0;
  highSince = 0;

  if (digitalRead(pirPin) == HIGH) {
    // Motion already present at startup: skip unlocking, stay where it is.
    // loop() will see the motion and run the lock sequence.
    lastState = LOW;
    lcd.clear();
    lcd.print("Motion at start");
  } else {
    // No motion at startup: unlock to 90
    lcd.clear();
    lcd.print("No motion");
    lcd.setCursor(0, 1);
    lcd.print("Unlocking...");
    moveServo(UNLOCK_ANGLE);
    showStatus(LOW);                             // "Motion: NONE / UNLOCKED A:90"
  }
}
void loop() {
  int motion = readMotion();

  if (motion != lastState) {
    lastState = motion;

    if (motion == HIGH) {
      lcd.clear();
      lcd.print("Motion detected");
      lcd.setCursor(0, 1);
      lcd.print("Locking...");

      digitalWrite(relayPin, RELAY_ON);          // 1. relay activates
      waitTracking(300);
      moveServo(LOCK_ANGLE);                     // 2. servo rotates CCW (lock)
      digitalWrite(ledPin, HIGH);                // 3. status LED ON
    } else {
      lcd.clear();
      lcd.print("No motion");
      lcd.setCursor(0, 1);
      lcd.print("Unlocking...");

      digitalWrite(ledPin, LOW);                 // status LED OFF
      moveServo(UNLOCK_ANGLE);                   // servo returns to 90
      digitalWrite(relayPin, RELAY_OFF);         // relay OFF
    }

    showStatus(motion);
  }

  delay(10);
}