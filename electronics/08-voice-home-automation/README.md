# Voice-Controlled Home Automation

Voice commands from a phone set the brightness of a 12V bulb and the speed of a 12V fan.

> **Status:** Built and tested on hardware.

## Components
- Arduino Uno
- HC-05 and a Bluetooth voice control app
- L298N
- 12V bulb, 12V fan, 12V supply
- 1k and 2k resistors

## How it works
- The app sends recognised text to the HC-05.
- The Uno sets bulb brightness and fan speed with PWM through the L298N.
- Commands: `day mode`, `night mode`, `sleep mode`, `light off`, `fan on`, `speed 1`, `speed 2`, `speed 3`, `fan off`.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/voice_home/voice_home.ino`](firmware/voice_home/voice_home.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Remove the ENA and ENB jumper caps. Disconnect the L298N 5V wire to the Uno while USB is connected.
2. Pair HC-05 (PIN is often 1234 or 0000).
3. Test commands one by one.

## Notes, safety and limits
- 12V DC loads only. Do not connect mains devices.
- Keep load current within the L298N rating.
