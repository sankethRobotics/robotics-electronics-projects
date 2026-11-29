# Smart Parking System with Web Simulator

Counts cars at entry and exit, shows free slots and controls a gate.

> **Status:** Updated after testing; retest needed.

## Components
- Arduino Uno
- 2 IR obstacle sensors
- Servo gate
- 16x2 I2C LCD

## How it works
- Entry opens the gate only if a slot is free.
- Exit frees a slot. If the lot is counted as empty, the exit gate stays closed.
- `simulator/index.html` demonstrates the same logic in a browser.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/parking/parking.ino`](firmware/parking/parking.ino)
- [`simulator/index.html`](simulator/index.html)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "LiquidCrystal I2C".
2. Adjust IR range and gate angles.
3. Open the simulator file in any browser.

## Notes, safety and limits
- The count assumes one car at a time and an empty lot at power-up.
- Use a separate 5V supply if the servo resets the board.
