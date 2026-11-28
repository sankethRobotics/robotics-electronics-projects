const int PIN = 25;

void setup() {
  ledcAttach(PIN, 500, 8);
}

void setOutput(int duty) {
  ledcWrite(PIN, 255 - duty);
}

void loop() {
  for (int d = 0; d <= 255; d += 5) { setOutput(d); delay(100); }
  for (int d = 255; d >= 0; d -= 5) { setOutput(d); delay(100); }
}
