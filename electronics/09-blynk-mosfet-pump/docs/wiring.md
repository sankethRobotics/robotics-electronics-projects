# Wiring

```mermaid
flowchart LR
  n0["ESP32"] ---|"GPIO26 via 220 ohm to gate"| n1["MOSFET"]
  n2["MOSFET gate"] ---|"10k to pull-down"| n3["GND"]
  n1["MOSFET"] ---|"drain to -"| n4["Pump"]
  n5["Pump supply"] ---|"+ to + (diode across pump, stripe to +)"| n4["Pump"]
  n1["MOSFET"] ---|"source to common"| n3["GND"]
  n6["Power source"] ---|"TODO: choose power source to power input"| n0["ESP32"]
  n0["ESP32"] ---|"GND to common"| n3["GND"]
  n5["Pump supply"] ---|"- (TODO: voltage and current) to common"| n3["GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| ESP32 | GPIO26 via 220 ohm | MOSFET | gate |
| MOSFET gate | 10k | GND | pull-down |
| MOSFET | drain | Pump | - |
| Pump supply | + | Pump | + (diode across pump, stripe to +) |
| MOSFET | source | GND | common |
| Power source | TODO: choose power source | ESP32 | power input |
| ESP32 | GND | GND | common |
| Pump supply | - (TODO: voltage and current) | GND | common |
