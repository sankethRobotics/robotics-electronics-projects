# Blynk MOSFET Pump Control

Turns a pump on and off from the Blynk phone app, with speed control.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- ESP32
- Logic-level N-channel MOSFET (for example IRLZ44N, check it suits 3.3V drive at your current)
- 1N4007 diode, 220 ohm and 10k resistors
- DC pump and supply

## How it works
- V0 switches the pump, V1 sets speed (0-255).
- Pump stops if the Blynk connection drops.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/pump_blynk/pump_blynk.ino`](firmware/pump_blynk/pump_blynk.ino)
- [`firmware/pump_blynk/arduino_secrets.example.h`](firmware/pump_blynk/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install the Blynk library and use ESP32 core 3.x.
2. Create a switch on V0 and a slider on V1.
3. In `firmware/pump_blynk`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values.
4. Upload the sketch. Never commit `arduino_secrets.h`.

## Notes, safety and limits
- A single diode rated for the pump current is required.
- Heat-sink the MOSFET if it warms up.
