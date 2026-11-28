# Voice-Controlled Home Automation

Voice commands from a phone switch a 12V bulb and fan.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Arduino Uno
- HC-05 and a Bluetooth voice control app
- L298N
- 12V bulb, 12V fan, 12V supply
- 1k and 2k resistors

## How it works
- The app sends recognised text.
- Commands: `light on`, `light off`, `fan on`, `fan off`, `all off`.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/voice_home/voice_home.ino`](firmware/voice_home/voice_home.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Keep ENA and ENB jumpers fitted.
2. Pair HC-05 (PIN is often 1234 or 0000).
3. Test commands one by one.

## Notes, safety and limits
- 12V DC loads only. Do not connect mains devices.
- Keep load current within the L298N rating.
