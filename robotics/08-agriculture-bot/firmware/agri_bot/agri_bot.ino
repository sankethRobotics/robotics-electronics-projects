#include <AFMotor.h>
#include <EEPROM.h>

AF_DCMotor m1(1), m2(2), m3(3), m4(4);
const byte SOIL = A0, TRIG = A1, ECHO = A2, PUMP = A3;
int dryValue, wetValue;
unsigned long lastWater = 0;
const byte MAX_DRY_RUNS = 3;  // pump runs in a row without the soil reading wet; adjust to suit
byte dryRuns = 0;
const int MIN_GAP = 50;  // TODO: check this suits your soil sensor

bool validCalibration(int dry, int wet) {
  if (dry < 0 || dry > 1023 || wet < 0 || wet > 1023) return false;
  return abs(dry - wet) >= MIN_GAP;
}

void saveCalibration(int dry, int wet) {
  if (!validCalibration(dry, wet)) {
    Serial.println(F("Rejected: dry and wet readings are too close"));
    return;
  }
  dryValue = dry;
  wetValue = wet;
  EEPROM.put(0, dryValue);
  EEPROM.put(2, wetValue);
  Serial.println(F("Saved"));
}

void drive(uint8_t dir) {
  m1.run(dir); m2.run(dir); m3.run(dir); m4.run(dir);
}

long distanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  // Open space gives a long echo (about 38 ms). No pulse at all means a sensor fault: treat as blocked.
  long us = pulseIn(ECHO, HIGH, 60000);
  return us ? us / 58 : 0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  digitalWrite(PUMP, HIGH);
  pinMode(PUMP, OUTPUT);
  m1.setSpeed(180); m2.setSpeed(180); m3.setSpeed(180); m4.setSpeed(180);
  EEPROM.get(0, dryValue);
  EEPROM.get(2, wetValue);
  if (!validCalibration(dryValue, wetValue)) { dryValue = 850; wetValue = 400; }
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'd') saveCalibration(analogRead(SOIL), wetValue);
    if (c == 'w') saveCalibration(dryValue, analogRead(SOIL));
  }
  int moisture = constrain(map(analogRead(SOIL), dryValue, wetValue, 0, 100), 0, 100);
  if (moisture >= 35) dryRuns = 0;
  if (moisture < 35 && dryRuns < MAX_DRY_RUNS && millis() - lastWater > 10000) {
    drive(RELEASE);
    digitalWrite(PUMP, LOW);
    delay(2000);
    digitalWrite(PUMP, HIGH);
    lastWater = millis();
    if (++dryRuns == MAX_DRY_RUNS) Serial.println(F("Pump stopped: soil still dry. Check probe and water, then reset."));
  }
  drive(distanceCm() < 20 ? RELEASE : FORWARD);
  delay(200);
}
