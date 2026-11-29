const int IN1 = 26, IN2 = 27, IN3 = 14, IN4 = 13, TRIG = 5, ECHO = 18, ENC_L = 34, ENC_R = 35, FAN = 23;
const float CM_PER_TICK = 1.02;
const float TURN_DEG = 90.0;
volatile long ticksL = 0, ticksR = 0;
float x = 0, y = 0, heading = 0;
long prevL = 0, prevR = 0;

void IRAM_ATTR isrL() { ticksL++; }
void IRAM_ATTR isrR() { ticksR++; }

void drive(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b); digitalWrite(IN3, c); digitalWrite(IN4, d);
}

long distanceCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  // Open space gives a long echo (about 38 ms). No pulse at all means a sensor fault: treat as blocked.
  long us = pulseIn(ECHO, HIGH, 60000);
  return us ? us / 58 : 0;
}

void updatePose() {
  long l = ticksL, r = ticksR;
  float d = ((l - prevL) + (r - prevR)) / 2.0 * CM_PER_TICK;
  prevL = l; prevR = r;
  x += d * cos(radians(heading));
  y += d * sin(radians(heading));
}

void setup() {
  Serial.begin(115200);
  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, HIGH);  // active LOW relay: HIGH = fan off
  int outs[] = {IN1, IN2, IN3, IN4, TRIG};
  for (int p : outs) pinMode(p, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(ENC_L, INPUT);
  pinMode(ENC_R, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENC_L), isrL, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_R), isrR, RISING);
  delay(3000);
  digitalWrite(FAN, LOW);
}

void loop() {
  if (distanceCm() < 20) {
    drive(0, 0, 0, 0); updatePose(); delay(200);
    drive(1, 0, 0, 1); delay(500);
    drive(0, 0, 0, 0); delay(200);
    heading -= TURN_DEG;
    prevL = ticksL; prevR = ticksR;
  } else {
    drive(1, 0, 1, 0);
    updatePose();
  }
  Serial.printf("x=%.1f y=%.1f heading=%.0f\n", x, y, heading);
  delay(100);
}
