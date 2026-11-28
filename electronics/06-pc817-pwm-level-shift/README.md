# PC817 Optocoupler PWM Level Shifting

Passes an ESP32 PWM signal to a 12V circuit with electrical isolation.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- ESP32
- PC817
- 330 ohm and 4.7k resistors
- 12V supply
- Oscilloscope or multimeter

## How it works
- ESP32 drives the optocoupler LED.
- The output transistor pulls the 12V pulled-up node low, so the output is inverted.
- Code compensates for the inversion.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/pwm_isolated/pwm_isolated.ino`](firmware/pwm_isolated/pwm_isolated.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Use ESP32 core 3.x.
2. Probe the collector and confirm 0-12V switching.

## Notes, safety and limits
- Keep the two grounds separate for isolation.
- PC817 is slow, so keep PWM frequency low.
- Output is a signal only; use a gate driver or logic input, not a motor directly.
- Before the ESP32 starts, the output sits high; account for that in the load.
