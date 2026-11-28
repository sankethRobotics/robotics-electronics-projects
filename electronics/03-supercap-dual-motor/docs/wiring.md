# Wiring

```mermaid
flowchart LR
  n0["XL4015"] ---|"OUT+ to input"| n1["TL431 cutoff stage"]
  n1["TL431 cutoff stage"] ---|"output to +"| n2["Supercap bank"]
  n2["Supercap bank"] ---|"+ and - to 12V and GND"| n3["L298N"]
  n4["Uno"] ---|"D5, D6, D7, D8 to IN1-IN4"| n3["L298N"]
  n4["Uno"] ---|"GND to GND"| n3["L298N"]
  n2["Supercap bank"] ---|"- to GND"| n5["Common GND"]
  n3["L298N"] ---|"GND to GND"| n5["Common GND"]
  n6["Charger supply"] ---|"TODO: voltage and current to IN+ / IN-"| n0["XL4015"]
  n0["XL4015"] ---|"OUT- to GND"| n5["Common GND"]
  n1["TL431 cutoff stage"] ---|"GND to GND"| n5["Common GND"]
  n7["Power source"] ---|"TODO: choose power source to power input"| n4["Uno"]
  n3["L298N"] ---|"OUT1-OUT4 to motor leads"| n8["2 DC motors"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| XL4015 | OUT+ | TL431 cutoff stage | input |
| TL431 cutoff stage | output | Supercap bank | + |
| Supercap bank | + and - | L298N | 12V and GND |
| Uno | D5, D6, D7, D8 | L298N | IN1-IN4 |
| Uno | GND | L298N | GND |
| Supercap bank | - | Common GND | GND |
| L298N | GND | Common GND | GND |
| Charger supply | TODO: voltage and current | XL4015 | IN+ / IN- |
| XL4015 | OUT- | Common GND | GND |
| TL431 cutoff stage | GND | Common GND | GND |
| Power source | TODO: choose power source | Uno | power input |
| L298N | OUT1-OUT4 | 2 DC motors | motor leads |
