#include <SoftwareSerial.h>
#include "config.h"

SoftwareSerial gsm(PIN_GSM_RX, PIN_GSM_TX);

byte leftCount = 0, rightCount = 0, smokeCount = 0;

bool pumpOn = false;
unsigned long pumpRunMs = 0, pumpTick = 0, pumpOffStamp = 0;

byte smsStep = 0;
unsigned long smsStamp = 0;
const byte SMS_SMOKE = 0, SMS_FLAME = 1;
byte smsType = SMS_SMOKE;
unsigned long lastSms[2] = {0, 0};
bool smsSentOnce[2] = {false, false};
bool flameQueued = false;

void setMotors(bool in1, bool in2, bool in3, bool in4) {
  digitalWrite(PIN_IN1, in1);
  digitalWrite(PIN_IN2, in2);
  digitalWrite(PIN_IN3, in3);
  digitalWrite(PIN_IN4, in4);
}

void stopMotors() { setMotors(LOW, LOW, LOW, LOW); }
void turnLeft()   { setMotors(LOW, HIGH, HIGH, LOW); }
void turnRight()  { setMotors(HIGH, LOW, LOW, HIGH); }

bool confirmed(byte pin, byte activeLevel, byte &count) {
  if (digitalRead(pin) == activeLevel) {
    if (count < CONFIRM_COUNT) count++;
  } else {
    count = 0;
  }
  return count >= CONFIRM_COUNT;
}

void pumpWrite(bool on) {
  pumpOn = on;
  digitalWrite(PIN_RELAY, on ? RELAY_ON : RELAY_OFF);
}

void updatePump(bool wanted) {
  unsigned long now = millis();
  if (pumpOn) pumpRunMs += now - pumpTick;
  pumpTick = now;

  // Run time is cleared only after a full rest with the pump off
  if (!pumpOn && now - pumpOffStamp >= PUMP_REST_MS) pumpRunMs = 0;

  bool allow = wanted && pumpRunMs < PUMP_MAX_MS;
  if (pumpOn && !allow) pumpOffStamp = now;
  pumpWrite(allow);
}

bool cooledDown(byte type) {
  return !smsSentOnce[type] || millis() - lastSms[type] >= SMS_COOLDOWN_MS;
}

void startSms(byte type) {
  smsType = type;
  gsm.println(F("AT+CMGF=1"));
  smsStep = 1;
  smsStamp = millis();
}

void handleAlerts(bool flame, bool smoke) {
  bool sendingFlame = smsStep != 0 && smsType == SMS_FLAME;
  if (flame && !sendingFlame && cooledDown(SMS_FLAME)) flameQueued = true;

  if (smsStep != 0 || millis() < WARMUP_MS) return;
  if (flameQueued) {
    flameQueued = false;
    startSms(SMS_FLAME);
  } else if (smoke && !flame && cooledDown(SMS_SMOKE)) {
    startSms(SMS_SMOKE);
  }
}

void updateSms() {
  unsigned long now = millis();
  while (gsm.available()) Serial.write(gsm.read());

  if (smsStep == 1 && now - smsStamp >= 1000) {
    gsm.print(F("AT+CMGS=\""));
    gsm.print(F(ALERT_PHONE));
    gsm.println(F("\""));
    smsStep = 2;
    smsStamp = now;
  } else if (smsStep == 2 && now - smsStamp >= 1000) {
    if (smsType == SMS_FLAME) gsm.print(F("ALERT: Flame detected by fire fighting bot."));
    else gsm.print(F("WARNING: Smoke detected by fire fighting bot."));
    gsm.write(26);
    smsStep = 3;
    smsStamp = now;
  } else if (smsStep == 3 && now - smsStamp >= 5000) {
    smsStep = 0;
    lastSms[smsType] = now;
    smsSentOnce[smsType] = true;
  }
}

void setup() {
  digitalWrite(PIN_RELAY, RELAY_OFF);
  pinMode(PIN_RELAY, OUTPUT);

  pinMode(PIN_FLAME_LEFT, INPUT);
  pinMode(PIN_FLAME_RIGHT, INPUT);
  pinMode(PIN_SMOKE, INPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);
  stopMotors();

  Serial.begin(9600);
  gsm.begin(9600);
  Serial.println(F("Flame response active. Smoke and SMS start after warm-up."));
}

void loop() {
  bool left  = confirmed(PIN_FLAME_LEFT, FLAME_ACTIVE, leftCount);
  bool right = confirmed(PIN_FLAME_RIGHT, FLAME_ACTIVE, rightCount);
  bool smoke = millis() >= WARMUP_MS && confirmed(PIN_SMOKE, SMOKE_ACTIVE, smokeCount);

  if (left && right) {
    stopMotors();
    updatePump(true);
  } else {
    updatePump(false);
    if (left) turnLeft();
    else if (right) turnRight();
    else stopMotors();
  }

  handleAlerts(left || right, smoke);

  updateSms();
  delay(20);
}
