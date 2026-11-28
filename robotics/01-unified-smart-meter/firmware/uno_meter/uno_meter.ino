#include <Wire.h>
#include <SoftwareSerial.h>
#include <INA226.h>
#include <Adafruit_INA219.h>

SoftwareSerial esp(2, 3);
INA226 bulb1(0x40);
INA226 bulb2(0x41);
Adafruit_INA219 mainMeter(0x44);

const byte R_B1 = 4, R_B2 = 5, R_VALVE = 6, R_PROT = 7, BUZZ = 8, R_MASTER = 9, R_FAN = 10, FLOW = A3, SMOKE = A0;
const byte ON = LOW, OFF = HIGH;
const int SMOKE_LIMIT = 350;
const float PULSES_PER_LITRE = 450.0;

float wh1 = 0, wh2 = 0, whMain = 0;
unsigned long pulses = 0, last = 0;
bool lastFlow = HIGH;

void setup() {
  const byte relays[] = {R_B1, R_B2, R_VALVE, R_PROT, R_MASTER, R_FAN};
  for (byte i = 0; i < 6; i++) { digitalWrite(relays[i], OFF); pinMode(relays[i], OUTPUT); }
  pinMode(BUZZ, OUTPUT);
  pinMode(FLOW, INPUT_PULLUP);
  Serial.begin(115200);
  esp.begin(9600);
  Wire.begin();
  bulb1.begin();
  bulb2.begin();
  bulb1.setMaxCurrentShunt(0.8, 0.1);
  bulb2.setMaxCurrentShunt(0.8, 0.1);
  mainMeter.begin();
  digitalWrite(R_MASTER, ON);
  last = millis();
}

void command(String c) {
  c.trim();
  if (c == "b1 on") digitalWrite(R_B1, ON);
  if (c == "b1 off") digitalWrite(R_B1, OFF);
  if (c == "b2 on") digitalWrite(R_B2, ON);
  if (c == "b2 off") digitalWrite(R_B2, OFF);
  if (c == "valve on") digitalWrite(R_VALVE, ON);
  if (c == "valve off") digitalWrite(R_VALVE, OFF);
}

void loop() {
  bool f = digitalRead(FLOW);
  if (f == LOW && lastFlow == HIGH) pulses++;
  lastFlow = f;
  if (Serial.available()) command(Serial.readStringUntil('\n'));

  unsigned long now = millis();
  if (now - last < 1000) return;
  float hours = (now - last) / 3600000.0;
  last = now;

  float p1 = bulb1.getBusVoltage() * bulb1.getCurrent_mA() / 1000.0;
  float p2 = bulb2.getBusVoltage() * bulb2.getCurrent_mA() / 1000.0;
  float pm = mainMeter.getBusVoltage_V() * mainMeter.getCurrent_mA() / 1000.0;
  wh1 += p1 * hours;
  wh2 += p2 * hours;
  whMain += pm * hours;

  int smoke = analogRead(SMOKE);
  bool alarm = smoke > SMOKE_LIMIT;
  digitalWrite(R_FAN, alarm ? ON : OFF);
  digitalWrite(BUZZ, alarm);

  String j = "{\"p1\":" + String(p1) + ",\"p2\":" + String(p2) + ",\"pm\":" + String(pm)
    + ",\"wh1\":" + String(wh1, 4) + ",\"wh2\":" + String(wh2, 4) + ",\"wh\":" + String(whMain, 4)
    + ",\"litres\":" + String(pulses / PULSES_PER_LITRE, 3) + ",\"smoke\":" + String(smoke) + ",\"fan\":" + String(alarm) + "}";
  esp.println(j);
  Serial.println(j);
}
