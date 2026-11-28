# Wiring

```mermaid
flowchart LR
  n0["Shield"] ---|"M1-M4 to 4 wheels"| n1["Motors"]
  n2["Uno"] ---|"A0 to AO"| n3["Soil sensor"]
  n2["Uno"] ---|"A1, A2 to TRIG, ECHO"| n4["HC-SR04"]
  n2["Uno"] ---|"A3 to IN"| n5["Pump relay"]
  n6["Power source"] ---|"TODO: choose power source to power input"| n2["Uno"]
  n0["Shield"] ---|"stacked on Uno (5V and GND) to headers"| n2["Uno"]
  n7["Motor battery"] ---|"TODO: voltage to EXT_PWR (remove PWR jumper)"| n0["Shield"]
  n2["Uno"] ---|"5V to VCC"| n3["Soil sensor"]
  n2["Uno"] ---|"GND to GND"| n3["Soil sensor"]
  n2["Uno"] ---|"5V to VCC"| n4["HC-SR04"]
  n2["Uno"] ---|"GND to GND"| n4["HC-SR04"]
  n2["Uno"] ---|"5V to VCC"| n5["Pump relay"]
  n2["Uno"] ---|"GND to GND"| n5["Pump relay"]
  n8["Pump supply"] ---|"+ (TODO: voltage) to COM"| n9["Pump relay contacts"]
  n9["Pump relay contacts"] ---|"NO to +"| n10["Pump"]
  n10["Pump"] ---|"- to -"| n8["Pump supply"]
  n8["Pump supply"] ---|"- to GND"| n2["Uno"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Shield | M1-M4 | Motors | 4 wheels |
| Uno | A0 | Soil sensor | AO |
| Uno | A1, A2 | HC-SR04 | TRIG, ECHO |
| Uno | A3 | Pump relay | IN |
| Power source | TODO: choose power source | Uno | power input |
| Shield | stacked on Uno (5V and GND) | Uno | headers |
| Motor battery | TODO: voltage | Shield | EXT_PWR (remove PWR jumper) |
| Uno | 5V | Soil sensor | VCC |
| Uno | GND | Soil sensor | GND |
| Uno | 5V | HC-SR04 | VCC |
| Uno | GND | HC-SR04 | GND |
| Uno | 5V | Pump relay | VCC |
| Uno | GND | Pump relay | GND |
| Pump supply | + (TODO: voltage) | Pump relay contacts | COM |
| Pump relay contacts | NO | Pump | + |
| Pump | - | Pump supply | - |
| Pump supply | - | Uno | GND |
