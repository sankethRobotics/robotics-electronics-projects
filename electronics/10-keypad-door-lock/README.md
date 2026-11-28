# Keypad Door Lock with LCD

Opens a servo latch when the right PIN is entered.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Arduino Uno
- 4x4 matrix keypad
- 16x2 I2C LCD
- Servo latch
- Buzzer

## How it works
- Enter the PIN and press `#`. `*` clears.
- Three wrong tries lock input for 30 s.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/door_lock/door_lock.ino`](firmware/door_lock/door_lock.ino)
- [`firmware/door_lock/arduino_secrets.example.h`](firmware/door_lock/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "Keypad" and "LiquidCrystal I2C".
2. In `firmware/door_lock`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values. Set `SECRET_PIN` there; the door stays locked until you do.
3. Upload the sketch.

## Notes, safety and limits
- Demonstration lock only; the PIN is stored in plain text and the lockout resets on power cycle.
