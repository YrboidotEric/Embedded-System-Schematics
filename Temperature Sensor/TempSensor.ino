#include <LiquidCrystal.h>
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);   

#define SDA_PIN 0                      
#define SCL_PIN 1                      
#define PCF     0x48                   
#define VREF    5.0
#define GAIN    4.0                    
#define R5 20.0                       
#define R6 1.0       

const float W  = R5 / (R5 + R6);       
const float V0 = 5.0 * R6 / (R5 + R6); 
const int relay[4] = {8, 9, 10, 11};  
const char* names[4] = {"GREEN", "WHITE", "BLUE", "RED"};

void line(int pin, bool high) { pinMode(pin, high ? INPUT : OUTPUT); delayMicroseconds(10); }
void i2cStart() { line(SDA_PIN, 1); line(SCL_PIN, 1); line(SDA_PIN, 0); line(SCL_PIN, 0); }
void i2cStop()  { line(SDA_PIN, 0); line(SCL_PIN, 1); line(SDA_PIN, 1); }

byte i2cTx(byte out, bool bit9) {
  byte in = 0;
  for (int i = 0; i < 8; i++) {
    line(SDA_PIN, out & 0x80);
    out <<= 1;
    line(SCL_PIN, 1);
    in = (in << 1) | digitalRead(SDA_PIN);
    line(SCL_PIN, 0);
  }
  line(SDA_PIN, bit9);
  line(SCL_PIN, 1);
  line(SCL_PIN, 0);
  line(SDA_PIN, 1);
  return in;
}

int readAdc() {
  i2cStart();
  i2cTx(PCF << 1, 1);                  
  i2cTx(0x00, 1);                     
  i2cStart();
  i2cTx((PCF << 1) | 1, 1);            
  i2cTx(0xFF, 0);                      
  byte v = i2cTx(0xFF, 1);            
  i2cStop();
  return v;
}

void show(String top, int led) {
  for (int i = 0; i < 4; i++) digitalWrite(relay[i], i == led ? LOW : HIGH);   
  String bottom = led < 0 ? "ALL LEDS OFF" : String(names[led]) + " LED ON";
  top += "                ";
  bottom += "                ";
  lcd.setCursor(0, 0); lcd.print(top.substring(0, 16));
  lcd.setCursor(0, 1); lcd.print(bottom.substring(0, 16));
}

void setup() {
  digitalWrite(SDA_PIN, LOW);          
  digitalWrite(SCL_PIN, LOW);
  lcd.begin(16, 2);
  for (int i = 0; i < 4; i++) {
    pinMode(relay[i], OUTPUT);
    digitalWrite(relay[i], HIGH);     
  }
}

void loop() {
  float vplus = readAdc() * VREF / 255.0 / GAIN;      
  int t = round((vplus - V0) / (0.01 * W));           
  if (t < 0) show("Temp: " + String(t) + " *C", 3);   
  else show("Temp: " + String(t) + " *C", t > 39 ? 2 : t > 29 ? 1 : t > 19 ? 0 : -1);
  delay(200);
}
