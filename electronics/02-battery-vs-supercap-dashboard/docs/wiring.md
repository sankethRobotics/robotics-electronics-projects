# Wiring

```mermaid
flowchart LR
  n0["Supercap + via 30k / 7.5k"] ---|"midpoint to A0"| n1["Arduino 1"]
  n2["Li-ion + via 30k / 7.5k"] ---|"midpoint to A0"| n3["Arduino 2"]
  n1["Arduino 1"] ---|"TX via 1k, 2k to GPIO16"| n4["ESP32"]
  n3["Arduino 2"] ---|"TX via 1k, 2k to GPIO25"| n4["ESP32"]
  n5["Power source A"] ---|"TODO: choose power source to power input"| n1["Arduino 1"]
  n6["Power source B"] ---|"TODO: choose power source to power input"| n3["Arduino 2"]
  n7["Power source C"] ---|"TODO: choose power source to power input"| n4["ESP32"]
  n8["Supercap bank"] ---|"- to GND"| n9["Common GND"]
  n10["Li-ion pack"] ---|"- to GND"| n9["Common GND"]
  n1["Arduino 1"] ---|"GND to GND"| n9["Common GND"]
  n3["Arduino 2"] ---|"GND to GND"| n9["Common GND"]
  n4["ESP32"] ---|"GND to GND"| n9["Common GND"]
  n11["Supercap divider"] ---|"7.5k lower end to GND"| n9["Common GND"]
  n12["Li-ion divider"] ---|"7.5k lower end to GND"| n9["Common GND"]
  n13["ESP32 GPIO16 junction"] ---|"2k to GND"| n9["Common GND"]
  n14["ESP32 GPIO25 junction"] ---|"2k to GND"| n9["Common GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Supercap + via 30k / 7.5k | midpoint | Arduino 1 | A0 |
| Li-ion + via 30k / 7.5k | midpoint | Arduino 2 | A0 |
| Arduino 1 | TX via 1k, 2k | ESP32 | GPIO16 |
| Arduino 2 | TX via 1k, 2k | ESP32 | GPIO25 |
| Power source A | TODO: choose power source | Arduino 1 | power input |
| Power source B | TODO: choose power source | Arduino 2 | power input |
| Power source C | TODO: choose power source | ESP32 | power input |
| Supercap bank | - | Common GND | GND |
| Li-ion pack | - | Common GND | GND |
| Arduino 1 | GND | Common GND | GND |
| Arduino 2 | GND | Common GND | GND |
| ESP32 | GND | Common GND | GND |
| Supercap divider | 7.5k lower end | Common GND | GND |
| Li-ion divider | 7.5k lower end | Common GND | GND |
| ESP32 GPIO16 junction | 2k | Common GND | GND |
| ESP32 GPIO25 junction | 2k | Common GND | GND |

## Power notes
- In each divider the 30k goes from pack + to A0 and the 7.5k from A0 to GND.
- This joins both pack negatives. Keep the two packs otherwise separate.
