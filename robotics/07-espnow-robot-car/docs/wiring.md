# Wiring

```mermaid
flowchart LR
  n0["Remote ESP32"] ---|"GPIO34, 35 to VRx, VRy"| n1["Joystick"]
  n0["Remote ESP32"] ---|"3.3V, GND to VCC, GND"| n1["Joystick"]
  n2["Car ESP32"] ---|"GPIO26, 27, 25 to IN1, IN2, ENA"| n3["L298N"]
  n2["Car ESP32"] ---|"GPIO14, 13, 33 to IN3, IN4, ENB"| n3["L298N"]
  n4["Power source"] ---|"TODO: remote power to power input"| n0["Remote ESP32"]
  n4["Power source"] ---|"TODO: car ESP32 power to power input"| n2["Car ESP32"]
  n5["Motor battery"] ---|"+ (TODO: voltage) to motor supply input"| n3["L298N"]
  n5["Motor battery"] ---|"- to GND"| n3["L298N"]
  n2["Car ESP32"] ---|"GND to GND"| n3["L298N"]
  n3["L298N"] ---|"OUT1-OUT4 to left and right sides"| n6["DC motors"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Remote ESP32 | GPIO34, 35 | Joystick | VRx, VRy |
| Remote ESP32 | 3.3V, GND | Joystick | VCC, GND |
| Car ESP32 | GPIO26, 27, 25 | L298N | IN1, IN2, ENA |
| Car ESP32 | GPIO14, 13, 33 | L298N | IN3, IN4, ENB |
| Power source | TODO: remote power | Remote ESP32 | power input |
| Power source | TODO: car ESP32 power | Car ESP32 | power input |
| Motor battery | + (TODO: voltage) | L298N | motor supply input |
| Motor battery | - | L298N | GND |
| Car ESP32 | GND | L298N | GND |
| L298N | OUT1-OUT4 | DC motors | left and right sides |
