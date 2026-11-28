# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D4 to bulb 1"| n1["Relay IN1"]
  n0["Uno"] ---|"D5 to bulb 2"| n2["Relay IN2"]
  n0["Uno"] ---|"D6 to water valve"| n3["Relay IN3"]
  n0["Uno"] ---|"D7 to protection"| n4["Relay IN4"]
  n0["Uno"] ---|"D9 to IN"| n5["Master relay"]
  n0["Uno"] ---|"D10 to IN"| n6["Fan relay"]
  n0["Uno"] ---|"D8 to +"| n7["Buzzer"]
  n0["Uno"] ---|"A3 to yellow signal"| n9["Flow sensor"]
  n0["Uno"] ---|"A0 to AO"| n10["MQ-2"]
  n0["Uno"] ---|"A4 / A5 to SDA / SCL (0x40, 0x41, 0x44)"| n11["INA meters"]
  n0["Uno"] ---|"D2 to GPIO17 (TX)"| n12["ESP32"]
  n0["Uno"] ---|"D3 via 1k, 2k to GND to GPIO16 (RX)"| n12["ESP32"]
  n13["15V 2A adapter"] ---|"+ / - to IN+ / IN-"| n14["Buck converter"]
  n14["Buck converter"] ---|"12V OUT (TODO: path through master relay and INA shunts) to bulbs, fan, valve"| n15["12V loads"]
  n14["Buck converter"] ---|"OUT- to GND"| n16["Common GND"]
  n17["Power source"] ---|"TODO: Uno power to power input"| n0["Uno"]
  n17["Power source"] ---|"TODO: ESP32 power to power input"| n12["ESP32"]
  n0["Uno"] ---|"GND to GND"| n16["Common GND"]
  n12["ESP32"] ---|"GND to GND"| n16["Common GND"]
  n18["ESP32 GPIO16 junction"] ---|"2k to GND"| n16["Common GND"]
  n0["Uno"] ---|"5V to VCC"| n11["INA meters"]
  n0["Uno"] ---|"GND to GND"| n11["INA meters"]
  n0["Uno"] ---|"5V to VCC"| n9["Flow sensor"]
  n0["Uno"] ---|"GND to GND"| n9["Flow sensor"]
  n0["Uno"] ---|"5V to VCC"| n10["MQ-2"]
  n0["Uno"] ---|"GND to GND"| n10["MQ-2"]
  n0["Uno"] ---|"GND to -"| n7["Buzzer"]
  n19["Relay supply"] ---|"TODO: 5V source to VCC"| n20["Relay modules"]
  n20["Relay modules"] ---|"GND to GND"| n16["Common GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D4 | Relay IN1 | bulb 1 |
| Uno | D5 | Relay IN2 | bulb 2 |
| Uno | D6 | Relay IN3 | water valve |
| Uno | D7 | Relay IN4 | protection |
| Uno | D9 | Master relay | IN |
| Uno | D10 | Fan relay | IN |
| Uno | D8 | Buzzer | + |
| Uno | A3 | Flow sensor | yellow signal |
| Uno | A0 | MQ-2 | AO |
| Uno | A4 / A5 | INA meters | SDA / SCL (0x40, 0x41, 0x44) |
| Uno | D2 | ESP32 | GPIO17 (TX) |
| Uno | D3 via 1k, 2k to GND | ESP32 | GPIO16 (RX) |
| 15V 2A adapter | + / - | Buck converter | IN+ / IN- |
| Buck converter | 12V OUT (TODO: path through master relay and INA shunts) | 12V loads | bulbs, fan, valve |
| Buck converter | OUT- | Common GND | GND |
| Power source | TODO: Uno power | Uno | power input |
| Power source | TODO: ESP32 power | ESP32 | power input |
| Uno | GND | Common GND | GND |
| ESP32 | GND | Common GND | GND |
| ESP32 GPIO16 junction | 2k | Common GND | GND |
| Uno | 5V | INA meters | VCC |
| Uno | GND | INA meters | GND |
| Uno | 5V | Flow sensor | VCC |
| Uno | GND | Flow sensor | GND |
| Uno | 5V | MQ-2 | VCC |
| Uno | GND | MQ-2 | GND |
| Uno | GND | Buzzer | - |
| Relay supply | TODO: 5V source | Relay modules | VCC |
| Relay modules | GND | Common GND | GND |

## Power notes
- TODO: draw the 12V load wiring through the relay contacts and INA shunts as built.
