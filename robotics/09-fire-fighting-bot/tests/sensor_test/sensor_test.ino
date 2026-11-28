void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT);
  pinMode(3, INPUT);
  pinMode(4, INPUT);
}

void loop() {
  Serial.print("Left=");
  Serial.print(digitalRead(2));
  Serial.print("  Right=");
  Serial.print(digitalRead(3));
  Serial.print("  Smoke=");
  Serial.println(digitalRead(4));
  delay(300);
}
