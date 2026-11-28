# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D2 to DATA"| n1["DHT11"]
  n0["Uno"] ---|"D3 to DO"| n2["Rain module"]
  n0["Uno"] ---|"D8 to +"| n3["Buzzer"]
  n0["Uno"] ---|"A4, A5 to SDA, SCL"| n4["LCD"]
  n5["Power source"] ---|"TODO: choose power source to power input"| n0["Uno"]
  n0["Uno"] ---|"5V to VCC"| n1["DHT11"]
  n0["Uno"] ---|"GND to GND"| n1["DHT11"]
  n0["Uno"] ---|"5V to VCC"| n2["Rain module"]
  n0["Uno"] ---|"GND to GND"| n2["Rain module"]
  n0["Uno"] ---|"5V to VCC"| n4["LCD"]
  n0["Uno"] ---|"GND to GND"| n4["LCD"]
  n0["Uno"] ---|"GND to -"| n3["Buzzer"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D2 | DHT11 | DATA |
| Uno | D3 | Rain module | DO |
| Uno | D8 | Buzzer | + |
| Uno | A4, A5 | LCD | SDA, SCL |
| Power source | TODO: choose power source | Uno | power input |
| Uno | 5V | DHT11 | VCC |
| Uno | GND | DHT11 | GND |
| Uno | 5V | Rain module | VCC |
| Uno | GND | Rain module | GND |
| Uno | 5V | LCD | VCC |
| Uno | GND | LCD | GND |
| Uno | GND | Buzzer | - |
