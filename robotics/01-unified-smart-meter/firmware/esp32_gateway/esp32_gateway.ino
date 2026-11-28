#include <WiFi.h>
#include <HTTPClient.h>
#include "arduino_secrets.h"

const char* SSID = SECRET_SSID;
const char* PASS = SECRET_PASS;
const char* URL = SECRET_URL;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  WiFi.begin(SSID, PASS);
}

void loop() {
  if (!Serial2.available()) return;
  String line = Serial2.readStringUntil('\n');
  line.trim();
  if (!line.startsWith("{") || !line.endsWith("}") || WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  http.begin(URL);
  http.addHeader("Content-Type", "application/json");
  Serial.println(http.POST(line));
  http.end();
}
