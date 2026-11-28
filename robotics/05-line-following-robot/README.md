# Advanced Line Following Robot

PD-controlled line follower using Teensy 3.6 and a QTR reflectance array.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Teensy 3.6
- Pololu QTR-8RC sensor array
- TB6612FNG motor driver
- 2 N20 high-speed motors
- Battery and 5V regulator, push button

## How it works
- Calibrates for a few seconds while you sweep it over the line.
- PD control sets the speed difference between the wheels.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/line_follower/line_follower.ino`](firmware/line_follower/line_follower.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install Teensyduino and the "QTRSensors" library.
2. Press the button, sweep the array across the line, then press again to start.
3. If it steers away from the line, swap the signs of correction.
4. Tune KP first with KD at 0, then add KD.

## Notes, safety and limits
- Teensy 3.6 pins are not 5V tolerant.
- Inspired by an Instructables build; this code and wiring were written independently and differ from it.
- TODO: add the link to the Instructables project.
- Gains are starting guesses.
