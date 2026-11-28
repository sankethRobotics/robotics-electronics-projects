#include <WiFi.h>
#include <HTTPClient.h>
#include "arduino_secrets.h"

const char* SSID = SECRET_SSID;
const char* PASS = SECRET_PASS;
const char* URL = SECRET_URL;
float supercap = 0, battery = 0;
unsigned long last = 0;

void setup() {
  Serial1.begin(9600, SERIAL_8N1, 25, -1);
  Serial2.begin(9600, SERIAL_8N1, 16, -1);
  WiFi.begin(SSID, PASS);
}

void loop() {
  if (Serial2.available()) supercap = Serial2.readStringUntil('\n').toFloat();
  if (Serial1.available()) battery = Serial1.readStringUntil('\n').toFloat();
  if (millis() - last < 2000 || WiFi.status() != WL_CONNECTED) return;
  last = millis();
  HTTPClient http;
  http.begin(URL);
  http.addHeader("Content-Type", "application/json");
  http.POST("{\"supercap\":" + String(supercap) + ",\"battery\":" + String(battery) + "}");
  http.end();
}
