# Solar Charging Circuit (TP4056 + MT3608)

Charges one Li-ion cell from a small solar panel and boosts it to 5V.

> **Status:** Reference wiring. Not yet tested on hardware.

## Components
- 5-6V solar panel
- TP4056 module with protection
- 1 protected 18650 cell
- MT3608 boost module
- Switch

## How it works
- TP4056 charges the cell.
- MT3608 boosts cell voltage to a 5V output.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`docs/test-log.md`](docs/test-log.md)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Set MT3608 to 5.0V before connecting a load.
2. Check panel open-circuit voltage stays within the TP4056 module input limit.
3. Connect cell, then panel.

## Notes, safety and limits
- No firmware is needed.
- Switch the load off while charging so charge termination works properly.
- This is not an MPPT charger.
- Li-ion cells can catch fire if shorted, overcharged or reversed. Use matched cells, a fuse, a proper BMS board, and never charge unattended.
