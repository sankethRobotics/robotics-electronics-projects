#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>
#include "arduino_secrets.h"

const String PIN_CODE = SECRET_PIN;
char keys[4][4] = {{'1','2','3','A'},{'4','5','6','B'},{'7','8','9','C'},{'*','0','#','D'}};
byte rows[4] = {2, 3, 4, 5};
byte cols[4] = {6, 7, 8, 9};
Keypad keypad = Keypad(makeKeymap(keys), rows, cols, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo latch;
String entry;
byte wrong = 0;

void prompt() {
  entry = "";
  lcd.clear();
  lcd.print("Enter PIN:");
}

void setup() {
  pinMode(11, OUTPUT);
  latch.attach(10);
  latch.write(0);
  lcd.init();
  lcd.backlight();
  prompt();
}

void loop() {
  char k = keypad.getKey();
  if (!k) return;
  if (k == '*') { prompt(); return; }
  if (k != '#') {
    if (entry.length() < 8) { entry += k; lcd.setCursor(entry.length() - 1, 1); lcd.print('*'); }
    return;
  }
  lcd.clear();
  if (entry == PIN_CODE) {
    wrong = 0;
    lcd.print("Door open");
    latch.write(90);
    delay(5000);
    latch.write(0);
  } else {
    lcd.print("Wrong PIN");
    digitalWrite(11, HIGH); delay(500); digitalWrite(11, LOW);
    if (++wrong >= 3) { lcd.setCursor(0, 1); lcd.print("Wait 30 s"); delay(30000); wrong = 0; }
  }
  delay(1000);
  prompt();
}
