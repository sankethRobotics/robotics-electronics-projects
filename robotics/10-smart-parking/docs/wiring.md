# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D2 to OUT"| n1["Entry IR"]
  n0["Uno"] ---|"D3 to OUT"| n2["Exit IR"]
  n0["Uno"] ---|"D9 to signal"| n3["Servo"]
  n0["Uno"] ---|"A4, A5 to SDA, SCL"| n4["LCD"]
  n5["Power source"] ---|"TODO: choose power source to power input"| n0["Uno"]
  n0["Uno"] ---|"5V to VCC"| n1["Entry IR"]
  n0["Uno"] ---|"GND to GND"| n1["Entry IR"]
  n0["Uno"] ---|"5V to VCC"| n2["Exit IR"]
  n0["Uno"] ---|"GND to GND"| n2["Exit IR"]
  n0["Uno"] ---|"5V to VCC"| n4["LCD"]
  n0["Uno"] ---|"GND to GND"| n4["LCD"]
  n6["Servo supply"] ---|"+ (TODO: voltage and current) to V+"| n3["Servo"]
  n6["Servo supply"] ---|"- to GND"| n3["Servo"]
  n6["Servo supply"] ---|"- to GND"| n0["Uno"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D2 | Entry IR | OUT |
| Uno | D3 | Exit IR | OUT |
| Uno | D9 | Servo | signal |
| Uno | A4, A5 | LCD | SDA, SCL |
| Power source | TODO: choose power source | Uno | power input |
| Uno | 5V | Entry IR | VCC |
| Uno | GND | Entry IR | GND |
| Uno | 5V | Exit IR | VCC |
| Uno | GND | Exit IR | GND |
| Uno | 5V | LCD | VCC |
| Uno | GND | LCD | GND |
| Servo supply | + (TODO: voltage and current) | Servo | V+ |
| Servo supply | - | Servo | GND |
| Servo supply | - | Uno | GND |

## Power notes
- Do not power the servo from the Uno 5V pin.
