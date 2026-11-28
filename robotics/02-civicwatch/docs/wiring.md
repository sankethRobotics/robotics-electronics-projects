# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"D5, D6 to IN1, IN2"| n1["L298N"]
  n0["Uno"] ---|"D7, D8 to IN3, IN4"| n1["L298N"]
  n0["Uno"] ---|"D9 to signal"| n2["Servo"]
  n0["Uno"] ---|"D10, D11 to TRIG, ECHO"| n3["Ultrasonic"]
  n0["Uno"] ---|"D12 to IN"| n4["Vacuum relay"]
  n0["Uno"] ---|"A0 to midpoint"| n5["Divider"]
  n0["Uno"] ---|"D2 to GPIO17"| n6["ESP32"]
  n0["Uno"] ---|"D3 via 1k, 2k to GPIO16"| n6["ESP32"]
  n7["Drive battery"] ---|"+ (TODO: voltage) to motor supply input"| n1["L298N"]
  n7["Drive battery"] ---|"- to GND"| n8["Common GND"]
  n1["L298N"] ---|"GND to GND"| n8["Common GND"]
  n7["Drive battery"] ---|"+ via TODO: 5V regulator to power input"| n9["Uno and ESP32"]
  n0["Uno"] ---|"GND to GND"| n8["Common GND"]
  n6["ESP32"] ---|"GND to GND"| n8["Common GND"]
  n1["L298N"] ---|"OUT1-OUT4 to paralleled per side"| n10["4 DC motors"]
  n0["Uno"] ---|"5V to VCC"| n3["Ultrasonic"]
  n3["Ultrasonic"] ---|"GND to GND"| n8["Common GND"]
  n11["Servo supply"] ---|"+ (TODO: 5V source and current) to V+"| n2["Servo"]
  n2["Servo"] ---|"GND to GND"| n8["Common GND"]
  n0["Uno"] ---|"5V to VCC"| n4["Vacuum relay"]
  n4["Vacuum relay"] ---|"GND to GND"| n8["Common GND"]
  n12["Vacuum battery"] ---|"+ to COM"| n13["Vacuum relay contacts"]
  n13["Vacuum relay contacts"] ---|"NO to +"| n14["12V fan"]
  n14["12V fan"] ---|"- to -"| n12["Vacuum battery"]
  n12["Vacuum battery"] ---|"- to GND"| n8["Common GND"]
  n7["Drive battery"] ---|"+ to 30k top end"| n5["Divider"]
  n5["Divider"] ---|"7.5k lower end to GND"| n8["Common GND"]
  n15["ESP32 GPIO16 junction"] ---|"2k to GND"| n8["Common GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | D5, D6 | L298N | IN1, IN2 |
| Uno | D7, D8 | L298N | IN3, IN4 |
| Uno | D9 | Servo | signal |
| Uno | D10, D11 | Ultrasonic | TRIG, ECHO |
| Uno | D12 | Vacuum relay | IN |
| Uno | A0 | Divider | midpoint |
| Uno | D2 | ESP32 | GPIO17 |
| Uno | D3 via 1k, 2k | ESP32 | GPIO16 |
| Drive battery | + (TODO: voltage) | L298N | motor supply input |
| Drive battery | - | Common GND | GND |
| L298N | GND | Common GND | GND |
| Drive battery | + via TODO: 5V regulator | Uno and ESP32 | power input |
| Uno | GND | Common GND | GND |
| ESP32 | GND | Common GND | GND |
| L298N | OUT1-OUT4 | 4 DC motors | paralleled per side |
| Uno | 5V | Ultrasonic | VCC |
| Ultrasonic | GND | Common GND | GND |
| Servo supply | + (TODO: 5V source and current) | Servo | V+ |
| Servo | GND | Common GND | GND |
| Uno | 5V | Vacuum relay | VCC |
| Vacuum relay | GND | Common GND | GND |
| Vacuum battery | + | Vacuum relay contacts | COM |
| Vacuum relay contacts | NO | 12V fan | + |
| 12V fan | - | Vacuum battery | - |
| Vacuum battery | - | Common GND | GND |
| Drive battery | + | Divider | 30k top end |
| Divider | 7.5k lower end | Common GND | GND |
| ESP32 GPIO16 junction | 2k | Common GND | GND |
