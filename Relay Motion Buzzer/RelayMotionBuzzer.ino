// RelayMotionBuzzer.ino
// Motion detected -> buzzer ON + red LEDs ON + green LEDs blinking for 30 seconds
// After 30 seconds -> buzzer OFF and all LEDs OFF, then wait for new motion

const int pirPin    = 1;   // PIR OUT  -> D1
const int buzzerPin = 2;   // Speaker  -> D2

const int relay1 = 6;      // IN1 -> green LED
const int relay2 = 7;      // IN2 -> green LED
const int relay3 = 8;      // IN3 -> red LED
const int relay4 = 9;      // IN4 -> red LED

#define RELAY_ON  LOW      // relay module is active-LOW
#define RELAY_OFF HIGH

const int buzzerTone = 1000;          // buzzer sound frequency (Hz)
const unsigned long alarmTime = 30000; // 30 seconds
const int blinkDelay = 500;            // green LED blink speed (ms)

int lastPir = LOW;

void allOff() {
  digitalWrite(relay1, RELAY_OFF);
  digitalWrite(relay2, RELAY_OFF);
  digitalWrite(relay3, RELAY_OFF);
  digitalWrite(relay4, RELAY_OFF);
  noTone(buzzerPin);
}

void setup() {
  // No Serial here: D1 is used by the PIR sensor
  pinMode(pirPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);
  pinMode(relay4, OUTPUT);
  allOff();
}

void loop() {
  int pir = digitalRead(pirPin);

  // Start the alarm only when NEW movement is detected (LOW -> HIGH)
  if (pir == HIGH && lastPir == LOW) {
    tone(buzzerPin, buzzerTone);        // buzzer ON
    digitalWrite(relay3, RELAY_ON);     // red LEDs ON
    digitalWrite(relay4, RELAY_ON);

    bool greenOn = false;
    unsigned long start = millis();

    while (millis() - start < alarmTime) {   // run for 30 seconds
      greenOn = !greenOn;                    // blink green LEDs
      digitalWrite(relay1, greenOn ? RELAY_ON : RELAY_OFF);
      digitalWrite(relay2, greenOn ? RELAY_ON : RELAY_OFF);
      delay(blinkDelay);
    }

    allOff();                           // buzzer OFF, all LEDs OFF
    pir = digitalRead(pirPin);          // re-check sensor before waiting again
  }

  lastPir = pir;
  delay(10);
}