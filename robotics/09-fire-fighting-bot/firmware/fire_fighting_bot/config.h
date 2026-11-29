#pragma once

// The alert phone number is in arduino_secrets.h
#include "arduino_secrets.h"

const byte PIN_FLAME_LEFT  = 2;
const byte PIN_FLAME_RIGHT = 3;
const byte PIN_SMOKE       = 4;
const byte PIN_IN1         = 5;
const byte PIN_IN2         = 6;
const byte PIN_IN3         = 7;
const byte PIN_IN4         = 8;
const byte PIN_RELAY       = 9;
const byte PIN_GSM_RX      = 10;  // connects to SIM900A TXD
const byte PIN_GSM_TX      = 11;  // connects to SIM900A RXD through divider

// Most modules are active LOW. Confirm with tests/sensor_test.
const byte FLAME_ACTIVE = LOW;
const byte SMOKE_ACTIVE = LOW;
const byte RELAY_ON     = LOW;
const byte RELAY_OFF    = HIGH;

const unsigned long PUMP_MAX_MS     = 10000;
const unsigned long PUMP_REST_MS    = 3000;
const unsigned long SMS_COOLDOWN_MS = 60000;
const byte CONFIRM_COUNT            = 3;
const unsigned long WARMUP_MS      = 30000;  // smoke sensor and GSM start-up
