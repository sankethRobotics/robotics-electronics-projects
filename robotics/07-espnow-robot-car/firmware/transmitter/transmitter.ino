#include <WiFi.h>
#include <esp_now.h>

uint8_t carMac[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
struct Packet { int16_t left; int16_t right; };

int axis(int pin) {
  int v = map(analogRead(pin), 0, 4095, -255, 255);
  return abs(v) < 30 ? 0 : v;
}

void setup() {
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, carMac, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  int turn = axis(34), throttle = axis(35);
  Packet p = { (int16_t)constrain(throttle + turn, -255, 255), (int16_t)constrain(throttle - turn, -255, 255) };
  esp_now_send(carMac, (uint8_t*)&p, sizeof(p));
  delay(50);
}
