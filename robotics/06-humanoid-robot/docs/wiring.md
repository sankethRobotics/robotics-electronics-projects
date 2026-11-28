# Wiring

```mermaid
flowchart LR
  n0["ESP32"] ---|"GPIO21, 22 to SDA, SCL"| n1["PCA9685"]
  n0["ESP32"] ---|"3.3V to VCC"| n1["PCA9685"]
  n2["Servo supply"] ---|"5-6V to V+"| n1["PCA9685"]
  n1["PCA9685"] ---|"0, 1, 2 to hip, knee, ankle"| n3["Left leg"]
  n1["PCA9685"] ---|"3, 4, 5 to hip, knee, ankle"| n4["Right leg"]
  n5["Power source"] ---|"TODO: choose power source to power input"| n0["ESP32"]
  n0["ESP32"] ---|"GND to GND"| n1["PCA9685"]
  n2["Servo supply"] ---|"- (TODO: current rating) to V+ terminal GND"| n1["PCA9685"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| ESP32 | GPIO21, 22 | PCA9685 | SDA, SCL |
| ESP32 | 3.3V | PCA9685 | VCC |
| Servo supply | 5-6V | PCA9685 | V+ |
| PCA9685 | 0, 1, 2 | Left leg | hip, knee, ankle |
| PCA9685 | 3, 4, 5 | Right leg | hip, knee, ankle |
| Power source | TODO: choose power source | ESP32 | power input |
| ESP32 | GND | PCA9685 | GND |
| Servo supply | - (TODO: current rating) | PCA9685 | V+ terminal GND |
