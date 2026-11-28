# PV Supply Simulation (simplified model)

A MATLAB script showing PV characteristics and maximum power point tracking, as a starting point for a single-phase PV supply study.

> **Status:** Run in GNU Octave; not yet run in MATLAB.

## Components
- MATLAB (base only)

## How it works
- Uses a simplified single-diode PV model.
- A perturb-and-observe loop finds the maximum power point while irradiance steps.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`simulation/pv_mppt.m`](simulation/pv_mppt.m)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Open the script in MATLAB and run it.
2. Compare power before and after the irradiance step.

## Notes, safety and limits
- This is not a reproduction of the referenced IEEE paper: no fuzzy-logic MPPT, mMLFOGI filter, H-bridge or grid model, and the wiring page is a block diagram only.
- Add your own Simscape model files and cite the paper.
- TODO: add the full IEEE paper citation.
