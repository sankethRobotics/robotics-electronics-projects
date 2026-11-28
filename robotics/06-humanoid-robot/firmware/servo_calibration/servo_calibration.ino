#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm;

void setAngle(int ch, int angle) {
  pwm.writeMicroseconds(ch, map(constrain(angle, 20, 160), 0, 180, 600, 2400));
}

void setup() {
  Serial.begin(115200);
  pwm.begin();
  pwm.setPWMFreq(50);
  for (int ch = 0; ch < 6; ch++) { setAngle(ch, 90); delay(300); }
}

void loop() {
  if (!Serial.available()) return;
  int ch = Serial.parseInt();
  int angle = Serial.parseInt();
  while (Serial.available()) Serial.read();
  if (ch >= 0 && ch < 6 && angle > 0) setAngle(ch, angle);
}
