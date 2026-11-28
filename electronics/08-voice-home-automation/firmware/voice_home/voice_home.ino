#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3);

void light(bool on) { digitalWrite(8, on); digitalWrite(9, LOW); }
void fan(bool on) { digitalWrite(10, on); digitalWrite(11, LOW); }

void setup() {
  for (int p = 8; p <= 11; p++) pinMode(p, OUTPUT);
  bt.begin(9600);
  bt.setTimeout(200);
}

void loop() {
  if (!bt.available()) return;
  String c = bt.readString();
  c.toLowerCase();
  c.replace("*", "");
  c.replace("#", "");
  c.trim();
  if (c == "light on") light(true);
  else if (c == "light off") light(false);
  else if (c == "fan on") fan(true);
  else if (c == "fan off") fan(false);
  else if (c == "all off") { light(false); fan(false); }
}
