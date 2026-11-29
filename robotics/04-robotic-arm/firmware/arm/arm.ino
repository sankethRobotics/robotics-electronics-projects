#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <SoftwareSerial.h>

Adafruit_PWMServoDriver pwm;
SoftwareSerial bt(2, 3);
const int N = 5;
const int MIN_US = 600, MAX_US = 2400;
int current[N] = {90, 90, 90, 90, 90};
int target[N] = {90, 90, 90, 90, 90};

void writeJoint(int j, int angle) {
  pwm.writeMicroseconds(j, map(angle, 0, 180, MIN_US, MAX_US));
}

bool isNumber(const String &s) {
  if (s.length() == 0 || s.length() > 3) return false;
  for (unsigned int i = 0; i < s.length(); i++)
    if (!isDigit(s[i])) return false;
  return true;
}

void setup() {
  bt.begin(9600);
  bt.setTimeout(100);
  pwm.begin();
  pwm.setPWMFreq(50);
  for (int j = 0; j < N; j++) writeJoint(j, current[j]);
}

void loop() {
  if (bt.available()) {
    String s = bt.readStringUntil('\n');
    int comma = s.indexOf(',');
    if (comma > 0) {
      String joint = s.substring(0, comma), angle = s.substring(comma + 1);
      joint.trim();
      angle.trim();
      if (isNumber(joint) && isNumber(angle)) {
        int j = joint.toInt();
        if (j < N) target[j] = constrain(angle.toInt(), 10, 170);
      }
    }
  }
  for (int j = 0; j < N; j++) {
    if (current[j] == target[j]) continue;
    current[j] += target[j] > current[j] ? 1 : -1;
    writeJoint(j, current[j]);
  }
  delay(15);
}
