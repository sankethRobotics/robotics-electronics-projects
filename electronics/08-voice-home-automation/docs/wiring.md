# Wiring

```mermaid
flowchart LR
  Uno["Uno"] ---|"D2 to TXD"| HC05["HC-05"]
  Uno["Uno"] ---|"D3 via divider to RXD"| HC05["HC-05"]
  Uno["Uno"] ---|"5V to VCC"| HC05["HC-05"]
  Uno["Uno"] ---|"GND to GND"| HC05["HC-05"]
  Uno["Uno"] ---|"D5, D7, D8 to ENA, IN1, IN2"| L298N["L298N"]
  Uno["Uno"] ---|"D6, D9, D10 to ENB, IN3, IN4"| L298N["L298N"]
  12Vadapter["12V adapter"] ---|"+ / - to 12V / GND"| L298N["L298N"]
  L298N["L298N"] ---|"GND to GND"| Uno["Uno"]
  L298N["L298N"] ---|"5V (keep 5V-EN jumper on) to 5V"| Uno["Uno"]
  L298N["L298N"] ---|"OUT1 / OUT2 to + / -"| 12Vbulb["12V bulb"]
  L298N["L298N"] ---|"OUT3 / OUT4 to + / -"| 12Vfan["12V fan"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D2 | HC-05 | TXD |
| Uno | D3 via divider | HC-05 | RXD |
| Uno | 5V | HC-05 | VCC |
| Uno | GND | HC-05 | GND |
| Uno | D5, D7, D8 | L298N | ENA, IN1, IN2 |
| Uno | D6, D9, D10 | L298N | ENB, IN3, IN4 |
| 12V adapter | + / - | L298N | 12V / GND |
| L298N | GND | Uno | GND |
| L298N | 5V (keep 5V-EN jumper on) | Uno | 5V |
| L298N | OUT1 / OUT2 | 12V bulb | + / - |
| L298N | OUT3 / OUT4 | 12V fan | + / - |

## Power notes
- The D3 divider is 1k from D3 to RXD and 2k from RXD to GND.
- Never connect 12V to the Uno 5V pin.
- Disconnect the L298N 5V to Uno 5V wire while USB is connected.
