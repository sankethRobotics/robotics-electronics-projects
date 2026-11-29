// ESP32 relay node. Reads two Arduinos over serial and posts each voltage as JSON over Wi-Fi.
// Supercapacitor Arduino: GPIO16. Li-ion Arduino: GPIO4. Needs ArduinoJson 7.
// Readings are buffered while the connection is down.
// GPIO16/17 are not free on ESP32 modules with PSRAM.

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "arduino_secrets.h"

// ============================= USER CONFIG =============================

// --- Your laptop's hotspot ---
const char* WIFI_SSID     = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;
const char* SERVER_HOST   = "192.168.137.1";         // laptop's hotspot IP - verify with ipconfig, see README
const uint16_t SERVER_PORT = 5000;                   // must match the port app.py runs on

// --- Sensor identity (must match server/app.py's SENSORS dict) ---
const int SENSOR_ID_SUPERCAP = 1;   // Arduino #1, wired to Serial2 (GPIO16/17)
const int SENSOR_ID_LIION    = 2;   // Arduino #2, wired to Serial1 (GPIO4/5)

// --- UART baud rate to each Arduino (must match the Arduino sketches) ---
const unsigned long ARDUINO_BAUD = 9600;

// --- Optional shared secret for /api/ingest ---
// Leave blank for local hotspot-only use. If you expose the website
// publicly (e.g. via ngrok - see README "Access it from anywhere") and set
// BMS_INGEST_TOKEN on the server, put the exact same string here so random
// internet visitors can't post fake readings to your database.
const char* INGEST_TOKEN = "";

// --- Sampling ---
const unsigned long SAMPLE_INTERVAL_MS = 2000;   // how often to send the latest known voltages

// --- Sanity check applied to every parsed reading from either Arduino ---
const float MIN_VALID_VOLTAGE = 0.0f;
const float MAX_VALID_VOLTAGE = 30.0f;

// --- Offline buffer (see "NO-GAP LOGGING" above) ---
const int BUFFER_CAPACITY = 600;      // both sensors combined; ~10 min of coverage at the default sample interval
const int MAX_FLUSH_PER_LOOP = 20;    // cap how many buffered readings to send per loop() pass, so catch-up doesn't block sampling for too long

// ============================ END USER CONFIG ===========================

unsigned long lastSampleMs = 0;

// --- Non-blocking line readers for each Arduino's UART ---
const uint8_t LINE_BUF_SIZE = 32;

char supercapLineBuf[LINE_BUF_SIZE];
uint8_t supercapLineLen = 0;

char liionLineBuf[LINE_BUF_SIZE];
uint8_t liionLineLen = 0;

// Latest known-good voltage from each Arduino. hasReading stays false until
// at least one valid line has arrived, so we never POST a bogus 0.0V before
// the first real reading shows up.
float latestSupercapVoltage = 0.0f;
bool  supercapHasReading = false;

float latestLiionVoltage = 0.0f;
bool  liionHasReading = false;

struct BufferedReading {
  uint8_t sensorId;
  float voltage;
  unsigned long capturedAtMillis;
};

BufferedReading buffer[BUFFER_CAPACITY];
int bufferHead = 0;   // next write position
int bufferCount = 0;  // number of valid entries currently buffered

// Reads whatever bytes are currently available on `port` into `buf`
// (tracked by `len`), without blocking. Returns true exactly once a
// complete line (terminated by '\n') has been assembled - the line is
// null-terminated in `buf` and `len` is reset to 0 for the next line.
// '\r' is ignored so it works whether the Arduino sends "\n" or "\r\n".
// A line longer than the buffer is discarded (len reset to 0) rather than
// silently truncated, to avoid parsing a chopped-up number as valid.
bool readLineNonBlocking(HardwareSerial &port, char *buf, uint8_t &len, uint8_t maxLen) {
  while (port.available()) {
    char c = port.read();
    if (c == '\n') {
      buf[len] = '\0';
      len = 0;
      return true;
    } else if (c == '\r') {
      // ignore
    } else if (len < maxLen - 1) {
      buf[len++] = c;
    } else {
      // Overflow - drop this line, wait for the next one.
      len = 0;
    }
  }
  return false;
}

// Parses a line as a voltage and, if it passes the sanity check, stores it
// into *voltageOut / *hasReadingOut. Returns true if the line was accepted.
bool parseVoltageLine(const char *line, float *voltageOut, bool *hasReadingOut) {
  char *endPtr = nullptr;
  float v = strtof(line, &endPtr);
  bool parsedSomething = (endPtr != line);
  if (parsedSomething && v > MIN_VALID_VOLTAGE && v < MAX_VALID_VOLTAGE) {
    *voltageOut = v;
    *hasReadingOut = true;
    return true;
  }
  return false;
}

void pushToBuffer(uint8_t sensorId, float voltage, unsigned long capturedAtMillis) {
  buffer[bufferHead] = {sensorId, voltage, capturedAtMillis};
  bufferHead = (bufferHead + 1) % BUFFER_CAPACITY;
  if (bufferCount < BUFFER_CAPACITY) {
    bufferCount++;
  } else {
    // Buffer is full - we just overwrote the oldest entry, so it's gone.
    Serial.println("Offline buffer full - dropping oldest unsent reading.");
  }
}

// Sends one reading. ageSeconds is how long ago it was actually captured
// (0 for a fresh reading being sent immediately). Returns true on success.
bool sendReadingRaw(int sensorId, float voltage, float ageSeconds) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = String("http://") + SERVER_HOST + ":" + String(SERVER_PORT) + "/api/ingest";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  if (strlen(INGEST_TOKEN) > 0) {
    http.addHeader("X-BMS-Token", INGEST_TOKEN);
  }
  http.setTimeout(3000);

  JsonDocument doc;
  doc["sensor_id"] = sensorId;
  doc["voltage"] = voltage;
  if (ageSeconds > 0.05) {
    doc["ageSeconds"] = ageSeconds;
  }
  String body;
  serializeJson(doc, body);

  int code = http.POST(body);
  bool ok = (code == 200);
  if (code <= 0) {
    Serial.print("POST failed for sensor ");
    Serial.print(sensorId);
    Serial.print(": ");
    Serial.println(http.errorToString(code));
  } else if (code != 200) {
    Serial.print("Server returned status ");
    Serial.print(code);
    Serial.print(" for sensor ");
    Serial.println(sensorId);
  }
  http.end();
  return ok;
}

// Tries to send a fresh reading right away; if that fails (WiFi down,
// laptop unreachable, etc.), buffers it instead of losing it.
void sendReading(int sensorId, float voltage, unsigned long capturedAtMillis) {
  if (!sendReadingRaw(sensorId, voltage, 0)) {
    pushToBuffer(sensorId, voltage, capturedAtMillis);
  }
}

// Sends buffered readings oldest-first, stopping as soon as one fails
// (no point hammering the server if we're still disconnected) or once
// MAX_FLUSH_PER_LOOP have gone out this pass.
void flushBuffer() {
  int sent = 0;
  while (bufferCount > 0 && sent < MAX_FLUSH_PER_LOOP) {
    int oldestIndex = (bufferHead - bufferCount + BUFFER_CAPACITY) % BUFFER_CAPACITY;
    BufferedReading &r = buffer[oldestIndex];
    float ageSeconds = (millis() - r.capturedAtMillis) / 1000.0f;
    if (!sendReadingRaw(r.sensorId, r.voltage, ageSeconds)) {
      break; // still can't reach the server - try again next loop
    }
    bufferCount--;
    sent++;
  }
  if (sent > 0) {
    Serial.print("Flushed ");
    Serial.print(sent);
    Serial.print(" buffered reading(s), ");
    Serial.print(bufferCount);
    Serial.println(" remaining.");
  }
}

void ensureWifiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to WiFi \"");
  Serial.print(WIFI_SSID);
  Serial.println("\"...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connected. IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Could not connect - will retry next cycle.");
  }
}

// Drains whatever is waiting on both Arduino UARTs right now, non-blocking.
// Called every loop() pass (not just on the sample tick) so lines never
// pile up in the ESP32's own UART hardware buffer between samples.
void pollArduinoSensors() {
  if (readLineNonBlocking(Serial2, supercapLineBuf, supercapLineLen, LINE_BUF_SIZE)) {
    if (!parseVoltageLine(supercapLineBuf, &latestSupercapVoltage, &supercapHasReading)) {
      Serial.print("Supercap: discarded invalid line \"");
      Serial.print(supercapLineBuf);
      Serial.println("\"");
    }
  }
  if (readLineNonBlocking(Serial1, liionLineBuf, liionLineLen, LINE_BUF_SIZE)) {
    if (!parseVoltageLine(liionLineBuf, &latestLiionVoltage, &liionHasReading)) {
      Serial.print("Li-ion: discarded invalid line \"");
      Serial.print(liionLineBuf);
      Serial.println("\"");
    }
  }
}

void setup() {
  Serial.begin(115200);                                          // USB debug monitor
  delay(300);

  Serial1.begin(ARDUINO_BAUD, SERIAL_8N1, 4, 5);                  // RX=4, TX=5   -> Arduino #2 (Li-ion)
  Serial2.begin(ARDUINO_BAUD, SERIAL_8N1, 16, 17);                // RX=16, TX=17 -> Arduino #1 (Supercapacitor)

  ensureWifiConnected();

  unsigned long now = millis();
  lastSampleMs = now - SAMPLE_INTERVAL_MS; // sample immediately on first loop
}

void loop() {
  // Always keep the latest voltage from each Arduino fresh, every pass -
  // not just on the sample tick - so a UART buffer never backs up.
  pollArduinoSensors();

  // Drain any backlog from a previous outage before sending fresh readings,
  // so the database fills in gaps in the right order.
  if (WiFi.status() == WL_CONNECTED && bufferCount > 0) {
    flushBuffer();
  }

  unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = now;

  ensureWifiConnected();

  Serial.print("Supercap: ");
  if (supercapHasReading) {
    Serial.print(latestSupercapVoltage, 2);
    Serial.print(" V");
  } else {
    Serial.print("no reading yet");
  }
  Serial.print("   Li-ion: ");
  if (liionHasReading) {
    Serial.print(latestLiionVoltage, 2);
    Serial.print(" V");
  } else {
    Serial.print("no reading yet");
  }
  if (bufferCount > 0) {
    Serial.print("   (");
    Serial.print(bufferCount);
    Serial.print(" buffered, unsent)");
  }
  Serial.println();

  // Only send once each Arduino has reported at least one real reading -
  // otherwise we'd log a false "0.0V" data point at startup.
  if (supercapHasReading) {
    sendReading(SENSOR_ID_SUPERCAP, latestSupercapVoltage, now);
  }
  if (liionHasReading) {
    sendReading(SENSOR_ID_LIION, latestLiionVoltage, now);
  }
}
