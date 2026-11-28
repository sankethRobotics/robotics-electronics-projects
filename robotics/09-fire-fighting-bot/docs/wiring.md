# Wiring

```mermaid
flowchart LR
  FL[Left flame sensor] -->|DO to D2| UNO[Arduino Uno]
  FR[Right flame sensor] -->|DO to D3| UNO
  SM[Smoke sensor] -->|DO to D4| UNO
  UNO -->|D5 D6 D7 D8 to IN1-IN4| L298[L298N driver]
  L298 -->|OUT1 OUT2| ML[Left motor]
  L298 -->|OUT3 OUT4| MR[Right motor]
  UNO -->|D9 to IN| RL[Relay module]
  RL -->|switches pump supply| PUMP[Water pump]
  GSM[SIM900A] -->|TXD to D10| UNO
  UNO -->|D11 via divider to RXD| GSM
```

## Pin table

| Part | Part pin | Connects to |
|---|---|---|
| Left flame sensor | VCC / GND / DO | 5V / GND / D2 |
| Right flame sensor | VCC / GND / DO | 5V / GND / D3 |
| Smoke sensor (MQ type) | VCC / GND / DO | 5V / GND / D4 |
| L298N | IN1, IN2 | D5, D6 (left motor) |
| L298N | IN3, IN4 | D7, D8 (right motor) |
| L298N | ENA, ENB | Keep jumpers fitted |
| L298N | 12V terminal / GND | Motor battery + / common GND |
| Relay module | VCC / GND / IN | 5V / GND / D9 |
| Relay contacts | COM / NO | Pump supply + / pump + |
| Pump | - | Pump supply - |
| SIM900A | TXD | D10 |
| SIM900A | RXD | D11 through divider |
| SIM900A | VCC / GND | Separate supply rated for the board (2 A capable) / common GND |

Divider: `D11 -- 1k -- RXD -- 2k -- GND`

## Power
- All grounds (Uno, L298N, relay, GSM, pump and motor supplies) are common.
- Match the pump and motor supply voltage to their ratings.
- Check your SIM900A board's printed input voltage before powering it.
- Do not power motors, pump or GSM from the Uno 5V pin.
- Fit a flyback diode (1N4007) across the pump, striped end to +.
