# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D2-D5 to rows 1-4"| n1["Keypad"]
  n0["Uno"] ---|"D6-D9 to columns 1-4"| n1["Keypad"]
  n0["Uno"] ---|"D10 to signal"| n2["Servo"]
  n0["Uno"] ---|"D11 to +"| n3["Buzzer"]
  n0["Uno"] ---|"A4, A5 to SDA, SCL"| n4["LCD"]
  n5["Power source"] ---|"TODO: choose power source to power input"| n0["Uno"]
  n0["Uno"] ---|"5V to VCC"| n4["LCD"]
  n0["Uno"] ---|"GND to GND"| n4["LCD"]
  n0["Uno"] ---|"GND to -"| n3["Buzzer"]
  n6["Servo supply"] ---|"+ (TODO: voltage and current) to V+"| n2["Servo"]
  n6["Servo supply"] ---|"- to GND"| n2["Servo"]
  n6["Servo supply"] ---|"- to GND"| n0["Uno"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D2-D5 | Keypad | rows 1-4 |
| Uno | D6-D9 | Keypad | columns 1-4 |
| Uno | D10 | Servo | signal |
| Uno | D11 | Buzzer | + |
| Uno | A4, A5 | LCD | SDA, SCL |
| Power source | TODO: choose power source | Uno | power input |
| Uno | 5V | LCD | VCC |
| Uno | GND | LCD | GND |
| Uno | GND | Buzzer | - |
| Servo supply | + (TODO: voltage and current) | Servo | V+ |
| Servo supply | - | Servo | GND |
| Servo supply | - | Uno | GND |

## Power notes
- Do not power the servo from the Uno 5V pin.
