#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial esp(2, 3);
Servo neck;
const byte IN1 = 5, IN2 = 6, IN3 = 7, IN4 = 8, TRIG = 10, ECHO = 11, VAC = 12;
bool running = false;
unsigned long lastCmd = 0, lastReport = 0;

void drive(bool a, bool b, bool c, bool d) {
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

void readCommands() {
  while (esp.available()) {
    String c = esp.readStringUntil('\n');
    c.trim();
    if (c.length() == 0) continue;
    lastCmd = millis();
    if (c == "START") running = true;
    if (c == "STOP") running = false;
    if (c == "VAC1") digitalWrite(VAC, LOW);
    if (c == "VAC0") digitalWrite(VAC, HIGH);
  }
}

void setup() {
  const byte outs[] = {IN1, IN2, IN3, IN4, TRIG};
  for (byte i = 0; i < 5; i++) pinMode(outs[i], OUTPUT);
  pinMode(ECHO, INPUT);
  digitalWrite(VAC, HIGH);
  pinMode(VAC, OUTPUT);
  neck.attach(9);
  neck.write(90);
  esp.begin(9600);
  esp.setTimeout(50);
}

// Waits while still reading commands. Returns false on STOP or a lost link.
bool waitRunning(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    readCommands();
    if (!running || millis() - lastCmd > 2000) {
      drive(0, 0, 0, 0);
      neck.write(90);
      return false;
    }
    delay(5);
  }
  return true;
}

void avoid() {
  drive(0, 0, 0, 0);
  neck.write(160); if (!waitRunning(400)) return;
  long left = distanceCm();
  neck.write(20); if (!waitRunning(500)) return;
  long right = distanceCm();
  neck.write(90); if (!waitRunning(300)) return;
  if (left > right) drive(0, 1, 1, 0);
  else drive(1, 0, 0, 1);
  if (!waitRunning(450)) return;
  drive(0, 0, 0, 0);
}

void loop() {
  readCommands();
  if (millis() - lastCmd > 2000) {
    running = false;
    digitalWrite(VAC, HIGH);
  }
  if (!running) drive(0, 0, 0, 0);
  else if (distanceCm() < 20) avoid();
  else drive(1, 0, 1, 0);

  if (millis() - lastReport > 1000) {
    lastReport = millis();
    float volts = analogRead(A0) * 5.0 / 1023.0 * 5.0;
    esp.println("{\"battery\":" + String(volts) + ",\"running\":" + String(running) + "}");
  }
  delay(40);
}
