# Wiring

```mermaid
flowchart LR
  n0["Teensy"] ---|"pins 14-21 to sensors 1-8"| n1["QTR array"]
  n0["Teensy"] ---|"3.3V to VCC"| n1["QTR array"]
  n0["Teensy"] ---|"2, 3, 4 to AIN1, AIN2, PWMA"| n2["TB6612"]
  n0["Teensy"] ---|"5, 6, 7 to BIN1, BIN2, PWMB"| n2["TB6612"]
  n0["Teensy"] ---|"8 to STBY"| n2["TB6612"]
  n0["Teensy"] ---|"9 to one leg"| n3["Button"]
  n4["Battery"] ---|"TODO: voltage to IN+ / IN-"| n5["5V regulator"]
  n5["5V regulator"] ---|"OUT+ to VIN"| n0["Teensy"]
  n5["5V regulator"] ---|"OUT- to GND"| n6["Common GND"]
  n0["Teensy"] ---|"GND to GND"| n6["Common GND"]
  n1["QTR array"] ---|"GND to GND"| n6["Common GND"]
  n4["Battery"] ---|"+ to VM (check motor and driver ratings)"| n2["TB6612"]
  n0["Teensy"] ---|"3.3V to VCC"| n2["TB6612"]
  n2["TB6612"] ---|"GND to GND"| n6["Common GND"]
  n4["Battery"] ---|"- to GND"| n6["Common GND"]
  n2["TB6612"] ---|"AO1 / AO2 to leads"| n7["Left motor"]
  n2["TB6612"] ---|"BO1 / BO2 to leads"| n8["Right motor"]
  n3["Button"] ---|"other leg to GND"| n6["Common GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Teensy | pins 14-21 | QTR array | sensors 1-8 |
| Teensy | 3.3V | QTR array | VCC |
| Teensy | 2, 3, 4 | TB6612 | AIN1, AIN2, PWMA |
| Teensy | 5, 6, 7 | TB6612 | BIN1, BIN2, PWMB |
| Teensy | 8 | TB6612 | STBY |
| Teensy | 9 | Button | one leg |
| Battery | TODO: voltage | 5V regulator | IN+ / IN- |
| 5V regulator | OUT+ | Teensy | VIN |
| 5V regulator | OUT- | Common GND | GND |
| Teensy | GND | Common GND | GND |
| QTR array | GND | Common GND | GND |
| Battery | + | TB6612 | VM (check motor and driver ratings) |
| Teensy | 3.3V | TB6612 | VCC |
| TB6612 | GND | Common GND | GND |
| Battery | - | Common GND | GND |
| TB6612 | AO1 / AO2 | Left motor | leads |
| TB6612 | BO1 / BO2 | Right motor | leads |
| Button | other leg | Common GND | GND |
