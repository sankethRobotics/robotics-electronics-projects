# Humanoid Robot (leg calibration stage)

First firmware stage for a roughly 35 cm humanoid: centre and trim leg servos.

> **Status:** Planning stage. Calibration code only, not tested on hardware.

## Components
- ESP32 dev module
- PCA9685
- MG996R leg servos (6 assumed here)
- High-current 5-6V supply
- 3D-printed frame (not included)

## How it works
- Type `channel angle` in the Serial Monitor to position one servo.
- All servos start centred.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/servo_calibration/servo_calibration.ino`](firmware/servo_calibration/servo_calibration.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "Adafruit PWM Servo Driver".
2. Centre servos before fitting horns.
3. Record the trim angle for each joint.

## Notes, safety and limits
- Planning-stage project: no walking gait, OLED eyes, speaker or microphone code yet.
- Hold the frame during testing.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
