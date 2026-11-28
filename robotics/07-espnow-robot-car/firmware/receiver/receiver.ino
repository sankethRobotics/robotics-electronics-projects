#include <WiFi.h>
#include <esp_now.h>

struct Packet { int16_t left; int16_t right; };
volatile int left = 0, right = 0;
volatile unsigned long lastPacket = 0;

void onReceive(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  if (len != sizeof(Packet)) return;
  Packet p;
  memcpy(&p, data, sizeof(p));
  left = p.left;
  right = p.right;
  lastPacket = millis();
}

void motor(int in1, int in2, int en, int s) {
  digitalWrite(in1, s > 0);
  digitalWrite(in2, s < 0);
  analogWrite(en, min(abs(s), 255));
}

void setup() {
  int outs[] = {26, 27, 25, 14, 13, 33};
  for (int p : outs) pinMode(p, OUTPUT);
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.println(WiFi.macAddress());
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {
  bool alive = millis() - lastPacket < 300;
  motor(26, 27, 25, alive ? left : 0);
  motor(14, 13, 33, alive ? right : 0);
  delay(20);
}
