// StepperRelayMotion.ino
// Button held     -> relay ON, green LED ON, stepper turns COUNTERCLOCKWISE
// Button released -> red LED ON, stepper turns CLOCKWISE back to the original position
// OLED shows the direction

#include <Stepper.h>
#include <U8x8lib.h>

const int buttonPin  = 1;   // push button (10k pull-down) -> D1
const int redRelay   = 4;   // Relay IN1 -> red LED
const int greenRelay = 5;   // Relay IN2 -> green LED

#define RELAY_ON  LOW       // relay module is active-LOW
#define RELAY_OFF HIGH

const int STEPS_PER_REV = 90;     // same as the working example
const int CCW_DIR = -1;           // change to 1 if the directions come out reversed

// L298: IN1..IN4 -> D6..D9
Stepper stepper(STEPS_PER_REV, 6, 7, 8, 9);

// OLED 128x32 on software I2C: SCL -> D2, SDA -> D3
U8X8_SSD1306_128X32_UNIVISION_SW_I2C oled(2, 3, U8X8_PIN_NONE);

long position = 0;          // steps away from the original position
int lastButton = -1;

void motorOff() {           // release the coils when stopped
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  digitalWrite(9, LOW);
}

void showScreen(const char* line1, const char* line2) {
  oled.clearDisplay();
  oled.drawString(0, 0, line1);
  oled.drawString(0, 2, line2);
}

void setup() {
  // No Serial: D1 is used by the button
  digitalWrite(redRelay, RELAY_OFF);
  digitalWrite(greenRelay, RELAY_OFF);
  pinMode(redRelay, OUTPUT);
  pinMode(greenRelay, OUTPUT);
  pinMode(buttonPin, INPUT);

  stepper.setSpeed(5);     // RPM
  motorOff();

  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  showScreen("STEPPER CONTROL", "Starting...");
  delay(1000);
}

void loop() {
  int button = digitalRead(buttonPin);

  if (button != lastButton) {               // button state changed
    lastButton = button;

    if (button == HIGH) {                   // pressed
      digitalWrite(redRelay, RELAY_OFF);
      digitalWrite(greenRelay, RELAY_ON);   // relay activates, green LED ON
      showScreen("COUNTERCLOCKWISE", "Button: PRESSED");
    } else {                                // released
      digitalWrite(greenRelay, RELAY_OFF);
      digitalWrite(redRelay, RELAY_ON);     // red LED ON
      showScreen("CLOCKWISE", position > 0 ? "Returning..." : "At start");
    }
  }

  if (button == HIGH) {
    stepper.step(CCW_DIR);                  // keep turning counterclockwise
    position++;
  } else if (position > 0) {
    stepper.step(-CCW_DIR);                 // turn clockwise back
    position--;
    if (position == 0) {
      motorOff();
      oled.drawString(0, 2, "At start        ");
    }
  }
}