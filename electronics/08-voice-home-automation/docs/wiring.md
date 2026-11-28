# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D2 to TXD"| n1["HC-05"]
  n0["Uno"] ---|"D3 via divider to RXD"| n1["HC-05"]
  n0["Uno"] ---|"D8, D9 to IN1, IN2 (bulb on OUT1/2)"| n2["L298N"]
  n0["Uno"] ---|"D10, D11 to IN3, IN4 (fan on OUT3/4)"| n2["L298N"]
  n3["12V supply"] ---|"+ / - to 12V / GND (common with Uno)"| n2["L298N"]
  n4["Power source"] ---|"TODO: choose power source to power input"| n0["Uno"]
  n0["Uno"] ---|"5V (check your HC-05 board) to VCC"| n1["HC-05"]
  n0["Uno"] ---|"GND to GND"| n1["HC-05"]
  n0["Uno"] ---|"GND to GND"| n2["L298N"]
  n5["HC-05 RXD junction"] ---|"2k to GND"| n0["Uno"]
  n2["L298N"] ---|"OUT1 / OUT2 to two leads"| n6["12V bulb"]
  n2["L298N"] ---|"OUT3 / OUT4 to + / -"| n7["12V fan"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D2 | HC-05 | TXD |
| Uno | D3 via divider | HC-05 | RXD |
| Uno | D8, D9 | L298N | IN1, IN2 (bulb on OUT1/2) |
| Uno | D10, D11 | L298N | IN3, IN4 (fan on OUT3/4) |
| 12V supply | + / - | L298N | 12V / GND (common with Uno) |
| Power source | TODO: choose power source | Uno | power input |
| Uno | 5V (check your HC-05 board) | HC-05 | VCC |
| Uno | GND | HC-05 | GND |
| Uno | GND | L298N | GND |
| HC-05 RXD junction | 2k | Uno | GND |
| L298N | OUT1 / OUT2 | 12V bulb | two leads |
| L298N | OUT3 / OUT4 | 12V fan | + / - |

## Power notes
- The D3 divider is 1k from D3 to RXD and 2k from RXD to GND.
