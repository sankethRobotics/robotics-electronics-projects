# Wiring

```mermaid
flowchart LR
  n0["ESP32"] ---|"GPIO26, 27 to IN1, IN2"| n1["L298N"]
  n0["ESP32"] ---|"GPIO14, 13 to IN3, IN4"| n1["L298N"]
  n0["ESP32"] ---|"GPIO5 to TRIG"| n2["HC-SR04"]
  n0["ESP32"] ---|"GPIO18 via divider to ECHO"| n2["HC-SR04"]
  n0["ESP32"] ---|"GPIO34 to OUT (add 10k pull-up to 3.3V)"| n3["Left encoder"]
  n0["ESP32"] ---|"GPIO35 to OUT (add 10k pull-up to 3.3V)"| n4["Right encoder"]
  n0["ESP32"] ---|"GPIO23 to IN"| n5["Fan relay"]
  n6["12V battery"] ---|"+ to motor supply input"| n1["L298N"]
  n6["12V battery"] ---|"+ / - to IN+ / IN-"| n7["5V buck"]
  n6["12V battery"] ---|"- to GND"| n8["Common GND"]
  n1["L298N"] ---|"GND to GND"| n8["Common GND"]
  n7["5V buck"] ---|"OUT+ to VIN / 5V"| n0["ESP32"]
  n0["ESP32"] ---|"GND to GND"| n8["Common GND"]
  n7["5V buck"] ---|"OUT- to GND"| n8["Common GND"]
  n1["L298N"] ---|"OUT1-OUT4 to paralleled per side"| n9["4 DC motors"]
  n7["5V buck"] ---|"OUT+ to VCC"| n2["HC-SR04"]
  n2["HC-SR04"] ---|"GND to GND"| n8["Common GND"]
  n10["HC-SR04 ECHO"] ---|"1k to GPIO18, then 2k to GND"| n8["Common GND"]
  n0["ESP32"] ---|"3.3V to VCC (check your encoder)"| n11["Encoders"]
  n11["Encoders"] ---|"GND to GND"| n8["Common GND"]
  n7["5V buck"] ---|"OUT+ to VCC"| n5["Fan relay"]
  n5["Fan relay"] ---|"GND to GND"| n8["Common GND"]
  n6["12V battery"] ---|"+ to COM"| n12["Fan relay contacts"]
  n12["Fan relay contacts"] ---|"NO to +"| n13["12V suction fan"]
  n13["12V suction fan"] ---|"- to GND"| n8["Common GND"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| ESP32 | GPIO26, 27 | L298N | IN1, IN2 |
| ESP32 | GPIO14, 13 | L298N | IN3, IN4 |
| ESP32 | GPIO5 | HC-SR04 | TRIG |
| ESP32 | GPIO18 via divider | HC-SR04 | ECHO |
| ESP32 | GPIO34 | Left encoder | OUT (add 10k pull-up to 3.3V) |
| ESP32 | GPIO35 | Right encoder | OUT (add 10k pull-up to 3.3V) |
| ESP32 | GPIO23 | Fan relay | IN |
| 12V battery | + | L298N | motor supply input |
| 12V battery | + / - | 5V buck | IN+ / IN- |
| 12V battery | - | Common GND | GND |
| L298N | GND | Common GND | GND |
| 5V buck | OUT+ | ESP32 | VIN / 5V |
| ESP32 | GND | Common GND | GND |
| 5V buck | OUT- | Common GND | GND |
| L298N | OUT1-OUT4 | 4 DC motors | paralleled per side |
| 5V buck | OUT+ | HC-SR04 | VCC |
| HC-SR04 | GND | Common GND | GND |
| HC-SR04 ECHO | 1k to GPIO18, then 2k | Common GND | GND |
| ESP32 | 3.3V | Encoders | VCC (check your encoder) |
| Encoders | GND | Common GND | GND |
| 5V buck | OUT+ | Fan relay | VCC |
| Fan relay | GND | Common GND | GND |
| 12V battery | + | Fan relay contacts | COM |
| Fan relay contacts | NO | 12V suction fan | + |
| 12V suction fan | - | Common GND | GND |
