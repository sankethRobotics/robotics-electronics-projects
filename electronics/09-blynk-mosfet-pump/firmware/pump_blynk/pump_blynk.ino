#include "arduino_secrets.h"
#define BLYNK_TEMPLATE_NAME "Pump"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

const int PUMP = 26;
bool pumpOn = false;
int speedValue = 200;

void apply() {
  ledcWrite(PUMP, pumpOn && Blynk.connected() ? speedValue : 0);
}

BLYNK_WRITE(V0) { pumpOn = param.asInt(); apply(); }
BLYNK_WRITE(V1) { speedValue = constrain(param.asInt(), 0, 255); apply(); }
BLYNK_DISCONNECTED() { pumpOn = false; ledcWrite(PUMP, 0); }

void setup() {
  ledcAttach(PUMP, 1000, 8);
  ledcWrite(PUMP, 0);
  Blynk.begin(BLYNK_AUTH_TOKEN, SECRET_SSID, SECRET_PASS);
}

void loop() {
  Blynk.run();
}
