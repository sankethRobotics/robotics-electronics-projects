# 3S Li-ion Battery Pack with BMS

A 12.6V pack from three 18650 cells with protection, balance taps and CC-CV charging.

> **Status:** Reference wiring. Not yet tested on hardware.

## Components
- 3 matched 18650 cells and 3 single holders
- 3S BMS board with balancing
- XL4015 CC-CV buck module
- Fuse sized to the load, switch, 15V or higher adapter

## How it works
- Cells are in series; the BMS monitors each junction.
- The XL4015 limits charging voltage to 12.6V and the current to a safe value.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`docs/test-log.md`](docs/test-log.md)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Charge-match the cells so voltages are within about 0.05V.
2. With nothing connected to its output, set XL4015 to 12.60V.
3. Set the current limit to within the cell rating (about 1A is conservative).
4. Connect B-, B1, B2, B+ in the order your BMS manual gives, then verify voltages with a multimeter.
5. Connect charger and load.

## Notes, safety and limits
- Board terminal names and wiring order differ between BMS modules; follow your board.
- No firmware is needed.
- Li-ion cells can catch fire if shorted, overcharged or reversed. Use matched cells, a fuse, a proper BMS board, and never charge unattended.
