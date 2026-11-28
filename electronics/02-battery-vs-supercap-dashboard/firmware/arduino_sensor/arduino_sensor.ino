void setup() {
  Serial.begin(9600);
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 20; i++) { sum += analogRead(A0); delay(5); }
  float volts = (sum / 20.0) * 5.0 / 1023.0 * 5.0;
  Serial.println(volts, 2);
  delay(900);
}
