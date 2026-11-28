#include <QTRSensors.h>

QTRSensors qtr;
const uint8_t N = 8;
uint16_t values[N];
const int AIN1 = 2, AIN2 = 3, PWMA = 4, BIN1 = 5, BIN2 = 6, PWMB = 7, STBY = 8, BTN = 9;
float KP = 0.07, KD = 0.6;
int BASE = 120, TOP = 220, lastError = 0;

void motor(int in1, int in2, int pwmPin, int speed) {
  digitalWrite(in1, speed >= 0);
  digitalWrite(in2, speed < 0);
  analogWrite(pwmPin, constrain(abs(speed), 0, TOP));
}

void setup() {
  int outs[] = {AIN1, AIN2, PWMA, BIN1, BIN2, PWMB, STBY};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  qtr.setTypeRC();
  qtr.setSensorPins((const uint8_t[]){14, 15, 16, 17, 18, 19, 20, 21}, N);
  while (digitalRead(BTN)) {}
  for (int i = 0; i < 200; i++) qtr.calibrate();
  delay(500);
  while (digitalRead(BTN)) {}
  delay(500);
  digitalWrite(STBY, HIGH);
}

void loop() {
  int error = (int)qtr.readLineBlack(values) - 3500;
  int correction = KP * error + KD * (error - lastError);
  lastError = error;
  motor(AIN1, AIN2, PWMA, BASE + correction);
  motor(BIN1, BIN2, PWMB, BASE - correction);
}
