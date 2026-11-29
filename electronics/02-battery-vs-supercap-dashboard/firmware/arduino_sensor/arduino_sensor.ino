// Voltage sensor node. Upload the same sketch to both Arduinos.
// Sends the pack voltage to the ESP32 over serial, for example "12.34".
// Adjust DIVIDER_RATIO until the reading matches a multimeter.
// Disconnect the ESP32 serial wires before uploading.

// ============================= USER CONFIG =============================
const uint8_t SENSOR_PIN = A0;
float DIVIDER_RATIO = 5.0f;             // (R1 + R2) / R2 for your divider module
const float ARDUINO_AREF_VOLTS = 5.0f;  // Arduino Uno/Nano default analog reference

const unsigned long SEND_INTERVAL_MS = 500;   // how often to send a reading
const unsigned long SERIAL_BAUD = 9600;       // must match ARDUINO_BAUD in bms_monitor.ino

const int ADC_SAMPLES = 8;   // averaged per reading, to reduce noise
// ============================ END USER CONFIG ===========================

unsigned long lastSendMs = 0;

float readVoltage() {
  uint32_t total = 0;
  for (int i = 0; i < ADC_SAMPLES; i++) {
    total += analogRead(SENSOR_PIN);
    delay(2);
  }
  float avgCounts = (float)total / ADC_SAMPLES;
  float pinVolts = (avgCounts / 1023.0f) * ARDUINO_AREF_VOLTS;
  return pinVolts * DIVIDER_RATIO;
}

void setup() {
  Serial.begin(SERIAL_BAUD);
}

void loop() {
  unsigned long now = millis();
  if (now - lastSendMs < SEND_INTERVAL_MS) return;
  lastSendMs = now;

  float voltage = readVoltage();
  Serial.println(voltage, 2);   // e.g. "12.34" followed by newline
}
