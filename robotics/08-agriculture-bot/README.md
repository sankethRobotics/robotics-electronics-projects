# Arduino Agriculture Bot

Drives along a row, waters when soil is dry and stops for obstacles.

> **Status:** Updated after testing; retest needed.

## Components
- Arduino Uno
- Adafruit-style L293D motor shield (AFMotor), 4 motors
- HC-SR04
- Soil moisture sensor
- Relay and water pump

## How it works
- Send `d` with the probe in dry soil and `w` in wet soil to store calibration in EEPROM. A reading less than 50 counts from the other value is rejected.
- Dry soil: stop and pump for 2 s, then wait for water to soak in. After 3 runs with the soil still dry, the pump stays off until the soil reads wet or the board is reset.
- Obstacle closer than 20 cm: stop.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/agri_bot/agri_bot.ino`](firmware/agri_bot/agri_bot.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "Adafruit Motor Shield library" (V1).
2. Calibrate dry and wet through Serial Monitor.
3. Test with the pump disconnected first.

## Notes, safety and limits
- The probe must stay in contact with soil; a lowering mechanism is not included.
- Pump relay assumed active LOW; power the pump separately.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
