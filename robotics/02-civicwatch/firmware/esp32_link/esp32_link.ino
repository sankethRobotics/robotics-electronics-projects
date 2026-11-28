#include <WiFi.h>
#include <HTTPClient.h>
#include "arduino_secrets.h"

const char* SSID = SECRET_SSID;
const char* PASS = SECRET_PASS;
const String BASE = SECRET_SERVER;
String status = "{}";

void setup() {
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  Serial2.setTimeout(50);
  WiFi.begin(SSID, PASS);
}

void loop() {
  while (Serial2.available()) status = Serial2.readStringUntil('\n');
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.setTimeout(800);
    http.begin(BASE + "/api/robot");
    http.addHeader("Content-Type", "application/json");
    if (http.POST(status) == 200) {
      String reply = http.getString();
      int split = reply.indexOf(',');
      Serial2.println(reply.substring(0, split));
      Serial2.println(reply.substring(split + 1));
    }
    http.end();
  }
  delay(500);
}
