# Fire Fighting Bot

A two-motor robot that turns towards a flame, sprays water with a pump and sends an SMS alert.

> **Status:** Updated after testing; retest needed.

## Features
- Two flame sensors for left/right direction
- Smoke sensor for early SMS warning
- Relay-switched water pump with a 10 s run limit that resets only after 3 s fully off
- SMS alert through SIM900A, with separate 60 s cooldowns for smoke and flame; a flame seen while a smoke SMS is sending is sent next

## Components
| Qty | Item |
|---|---|
| 1 | Arduino Uno |
| 2 | Flame sensor module |
| 1 | Smoke sensor module (MQ type) |
| 1 | L298N motor driver |
| 2 | DC gear motors, wheels, chassis, caster |
| 1 | Relay module (1 channel) |
| 1 | DC water pump, tube, water tank |
| 1 | SIM900A GSM board and a 2G-capable SIM card (Jio will not work) |
| - | Batteries/supplies, 1k and 2k resistors, 1N4007, jumper wires |

**SIM requirement:** the SIM900A needs a 2G-capable SIM and 2G coverage. A Jio SIM will not work.

## How it works
| Left flame | Right flame | Action |
|---|---|---|
| No | No | Stop |
| Yes | No | Turn left |
| No | Yes | Turn right |
| Yes | Yes | Stop and run pump |

Smoke alone sends a warning SMS and does not start the pump. The bot does not drive forward; it aims and sprays from where it stands.

Flame detection and the pump work from power-up. Smoke detection and SMS start after a 30 s warm-up.

## Files
```
firmware/fire_fighting_bot/fire_fighting_bot.ino   main program
firmware/fire_fighting_bot/config.h                pins and settings
firmware/fire_fighting_bot/arduino_secrets.example.h   phone number template
tests/sensor_test/sensor_test.ino                  check sensor logic levels
docs/wiring.md                                     circuit diagram and pin table
```

## Setup
1. Wire the circuit using [docs/wiring.md](docs/wiring.md).
2. Upload `sensor_test` and open Serial Monitor at 9600. Note the value on detection and adjust each sensor's potentiometer.
3. In `firmware/fire_fighting_bot`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values. Set the active levels in `config.h`.
4. Disconnect the pump and lift the wheels, then upload the main sketch.
5. Check turn direction. If a wheel runs backwards, swap its two motor wires.
6. Reconnect the pump and test.

## Troubleshooting
| Problem | Check |
|---|---|
| Pump runs at power-up | Set `RELAY_ON` / `RELAY_OFF` to match your relay |
| Uno or GSM resets | Weak supply or missing common ground |
| No SMS | SIM balance, 2G signal, antenna, number format, TXD/RXD wiring |
| False flame detection | Sunlight or lamps; lower sensor sensitivity |

## Safety
Educational prototype, not a certified fire safety device. Test with a candle under adult supervision, keep an extinguisher nearby, and keep water away from the electronics.

## Future work
Distance sensor for approach, servo-swept nozzle, water level sensing, SMS delivery check.
