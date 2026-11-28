void drive(int a, int b, int c, int d) {
  digitalWrite(5, a); digitalWrite(6, b); digitalWrite(7, c); digitalWrite(8, d);
}

void setup() {
  for (int p = 5; p <= 8; p++) pinMode(p, OUTPUT);
}

void loop() {
  drive(1, 0, 1, 0);
  delay(3000);
  drive(0, 0, 0, 0);
  delay(2000);
}
