# Supercapacitor-Powered Dual Motor System

A supercapacitor bank charged by a CC-CV module with overvoltage cutoff, driving two motors.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Supercapacitor bank with balancing (rated above the charge voltage)
- XL4015 CC-CV module
- TL431 with resistors and a P-channel MOSFET cutoff stage
- L298N, 2 DC motors, Arduino Uno
- Discharge resistor

## How it works
- XL4015 limits charge current and voltage.
- The TL431 stage disconnects charging if voltage exceeds the set point.
- The Uno alternates the motors on and off.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/motor_demo/motor_demo.ino`](firmware/motor_demo/motor_demo.ino)
- [`docs/cutoff-design.md`](docs/cutoff-design.md)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Set the XL4015 voltage and current with no load.
2. Test the cutoff with a bench supply.
3. Connect the bank and watch the voltage during the first charge.

## Notes, safety and limits
- The cutoff stage is described, not fully specified.
- Supercapacitors deliver very high short-circuit current; discharge through a resistor before handling.
- L298N drops a few volts and stalls as the bank drains.
