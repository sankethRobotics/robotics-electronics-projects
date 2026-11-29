/*
  =====================================================================
   VOICE CONTROLLED HOME AUTOMATION
   Arduino Uno + HC-05 + L298N + 12V DC Bulb + 12V DC Fan
  =====================================================================

  CONNECTIONS

  1) HC-05 Bluetooth module -> Arduino Uno
     VCC  -> 5V
     GND  -> GND
     TXD  -> D2   (Arduino receives)
     RXD  -> D3   THROUGH A VOLTAGE DIVIDER (HC-05 RXD is 3.3V):

               D3 ---[1k]---+---> HC-05 RXD
                            |
                          [2k]
                            |
                           GND

  2) L298N -> Arduino Uno   (REMOVE the ENA and ENB jumper caps)
     ENA  -> D5   (PWM, bulb brightness)
     IN1  -> D7
     IN2  -> D8
     ENB  -> D6   (PWM, fan speed)
     IN3  -> D9
     IN4  -> D10

  3) Loads -> L298N
     12V Bulb (+) -> OUT1
     12V Bulb (-) -> OUT2
     12V Fan  (+) -> OUT3   (red wire)
     12V Fan  (-) -> OUT4   (black wire)

  4) Power
     12V adapter (+) -> L298N "12V" terminal
     12V adapter (-) -> L298N GND
     L298N GND       -> Arduino GND   (COMMON GROUND, compulsory)
     L298N "5V"      -> Arduino 5V    (keep the L298N 5V-EN jumper ON)

     Disconnect the L298N 5V -> Arduino 5V wire while USB is connected.
     Never connect 12V to the Arduino 5V pin.

  ---------------------------------------------------------------------
  VOICE / TEXT COMMANDS (HC-05 default baud 9600, pair PIN 1234 or 0000)

     day mode     -> bulb full brightness
     night mode   -> bulb medium brightness
     sleep mode   -> bulb very dim
     light off    -> bulb off
     fan on       -> fan starts at speed 1
     speed 1      -> low     (only if fan is ON)
     speed 2      -> medium  (only if fan is ON)
     speed 3      -> high    (only if fan is ON)
     fan off      -> fan off

     Modes change only the bulb. Fan commands change only the fan.
  =====================================================================
*/

#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3);          // RX, TX

// ---------- Pins ----------
const int ENA = 5;                // bulb PWM
const int IN1 = 7;
const int IN2 = 8;
const int ENB = 6;                // fan PWM
const int IN3 = 9;
const int IN4 = 10;

// ---------- PWM values (0-255), change as required ----------
const int BULB_DAY   = 255;
const int BULB_NIGHT = 120;
const int BULB_SLEEP = 35;

const int FAN_SPEED1 = 140;
const int FAN_SPEED2 = 190;
const int FAN_SPEED3 = 255;

// ---------- State ----------
bool fanOn = false;
int  fanLevel = 0;

String buffer = "";
unsigned long lastCharTime = 0;

// ---------------------------------------------------------------------
void sendStatus(const String &msg) {
  Serial.println(msg);
  BT.println(msg);
}

void setBulb(int pwm, const String &name) {
  analogWrite(ENA, pwm);
  sendStatus(name + " (bulb PWM " + String(pwm) + ")");
}

void setFanSpeed(int level) {
  int pwm = FAN_SPEED1;
  if (level == 2) pwm = FAN_SPEED2;
  if (level == 3) pwm = FAN_SPEED3;

  fanLevel = level;
  analogWrite(ENB, pwm);
  sendStatus("Fan speed " + String(level) + " (PWM " + String(pwm) + ")");
}

void turnFanOn() {
  if (fanOn) {
    sendStatus("Fan already ON, speed " + String(fanLevel));
    return;
  }
  fanOn = true;
  analogWrite(ENB, 255);          // short kick so the motor starts reliably
  delay(300);
  setFanSpeed(1);                 // always start at speed 1
}

void turnFanOff() {
  fanOn = false;
  fanLevel = 0;
  analogWrite(ENB, 0);
  sendStatus("Fan OFF");
}

// Returns 1, 2 or 3 from the words after "speed", or 0 if not understood.
// Includes common voice recognition mistakes (to/too, tree, won).
int readLevel(const String &cmd) {
  String s = cmd.substring(cmd.indexOf("speed") + 5);

  if (s.indexOf('3') >= 0 || s.indexOf("three") >= 0 || s.indexOf("tree") >= 0) return 3;
  if (s.indexOf('1') >= 0 || s.indexOf("one") >= 0   || s.indexOf("won") >= 0)  return 1;
  if (s.indexOf('2') >= 0 || s.indexOf("two") >= 0   || s.indexOf("to") >= 0)   return 2;
  return 0;
}

void handleCommand(String cmd) {
  cmd.toLowerCase();
  cmd.replace("*", "");           // some voice apps send *command#
  cmd.trim();
  if (cmd.length() == 0) return;

  Serial.println("Received: [" + cmd + "]");

  // ----- Bulb modes -----
  if (cmd.indexOf("day") >= 0)        { setBulb(BULB_DAY,   "Day mode");   return; }
  if (cmd.indexOf("night") >= 0)      { setBulb(BULB_NIGHT, "Night mode"); return; }
  if (cmd.indexOf("sleep") >= 0)      { setBulb(BULB_SLEEP, "Sleep mode"); return; }
  if (cmd.indexOf("light off") >= 0 ||
      cmd.indexOf("bulb off") >= 0)   { setBulb(0, "Light OFF");           return; }

  // ----- Fan -----
  if (cmd.indexOf("fan off") >= 0 || cmd.indexOf("fan of") >= 0) {
    turnFanOff();
    return;
  }

  if (cmd.indexOf("speed") >= 0) {
    if (!fanOn) {
      sendStatus("Ignored: say FAN ON first");
      return;
    }
    int level = readLevel(cmd);
    if (level > 0) setFanSpeed(level);
    else           sendStatus("Say speed 1, 2 or 3");
    return;
  }

  if (cmd.indexOf("fan on") >= 0) {
    turnFanOn();
    return;
  }

  sendStatus("Unknown command: " + cmd);
}

// ---------------------------------------------------------------------
void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // everything OFF at power up
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  // fixed direction for both channels
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.begin(9600);
  BT.begin(9600);
  sendStatus("Home automation ready");
}

void loop() {
  while (BT.available()) {
    char c = BT.read();
    lastCharTime = millis();

    if (c == '#' || c == '\n' || c == '\r') {
      handleCommand(buffer);
      buffer = "";
    } else if (buffer.length() < 40) {
      buffer += c;
    }
  }

  // apps that send no end character: run the command after a short pause
  if (buffer.length() > 0 && millis() - lastCharTime > 100) {
    handleCommand(buffer);
    buffer = "";
  }
}