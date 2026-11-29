#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gate;
const byte ENTRY = 2, EXIT = 3, TOTAL = 4;
byte freeSlots = TOTAL;

void show(const char* msg) {
  lcd.clear();
  lcd.print(msg);
  lcd.setCursor(0, 1);
  lcd.print("Free slots: ");
  lcd.print(freeSlots);
}

void passCar(byte sensor) {
  gate.write(90);
  delay(1000);
  while (digitalRead(sensor) == LOW) delay(50);
  delay(2000);
  gate.write(0);
}

void setup() {
  pinMode(ENTRY, INPUT);
  pinMode(EXIT, INPUT);
  gate.attach(9);
  gate.write(0);
  lcd.init();
  lcd.backlight();
  show("Welcome");
}

void loop() {
  if (digitalRead(ENTRY) == LOW) {
    if (freeSlots > 0) { freeSlots--; show("Car entering"); passCar(ENTRY); }
    else { show("Parking full"); delay(2000); }
    show("Welcome");
  } else if (digitalRead(EXIT) == LOW) {
    if (freeSlots < TOTAL) { freeSlots++; show("Car leaving"); passCar(EXIT); }
    else { show("Already empty"); delay(2000); }
    show("Welcome");
  }
}
