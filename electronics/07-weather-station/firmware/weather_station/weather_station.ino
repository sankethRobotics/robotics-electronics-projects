#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

DHT dht(2, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(3, INPUT);
  pinMode(8, OUTPUT);
  dht.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  bool rain = digitalRead(3) == LOW;
  digitalWrite(8, rain);
  lcd.clear();
  if (isnan(t) || isnan(h)) {
    lcd.print("Sensor error");
  } else {
    lcd.print("T:"); lcd.print(t, 1); lcd.print("C H:"); lcd.print(h, 0); lcd.print("%");
  }
  lcd.setCursor(0, 1);
  lcd.print(rain ? "Rain detected" : "No rain");
  delay(2000);
}
