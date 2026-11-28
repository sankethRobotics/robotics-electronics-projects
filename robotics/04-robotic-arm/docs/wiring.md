# Wiring

```mermaid
flowchart LR
  n0["Uno"] ---|"A4, A5 to SDA, SCL"| n1["PCA9685"]
  n0["Uno"] ---|"5V to VCC"| n1["PCA9685"]
  n2["Buck output"] ---|"set to servo rating to V+ terminal"| n1["PCA9685"]
  n0["Uno"] ---|"D2 to TXD"| n3["HC-05"]
  n0["Uno"] ---|"D3 via divider to RXD"| n3["HC-05"]
  n1["PCA9685"] ---|"channels 0-4 to base to wrist"| n4["Servos"]
  n5["Power source"] ---|"TODO: choose power source to power input"| n0["Uno"]
  n0["Uno"] ---|"GND to GND"| n1["PCA9685"]
  n6["Supply"] ---|"TODO: voltage and current to IN+ / IN-"| n7["Buck converter"]
  n7["Buck converter"] ---|"OUT- to V+ terminal GND"| n1["PCA9685"]
  n8["1000 uF capacitor"] ---|"+ (TODO: voltage rating) to V+"| n1["PCA9685"]
  n8["1000 uF capacitor"] ---|"- to GND"| n1["PCA9685"]
  n0["Uno"] ---|"5V (check your HC-05 board) to VCC"| n3["HC-05"]
  n0["Uno"] ---|"GND to GND"| n3["HC-05"]
  n9["HC-05 RXD junction"] ---|"2k to GND"| n0["Uno"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Uno | A4, A5 | PCA9685 | SDA, SCL |
| Uno | 5V | PCA9685 | VCC |
| Buck output | set to servo rating | PCA9685 | V+ terminal |
| Uno | D2 | HC-05 | TXD |
| Uno | D3 via divider | HC-05 | RXD |
| PCA9685 | channels 0-4 | Servos | base to wrist |
| Power source | TODO: choose power source | Uno | power input |
| Uno | GND | PCA9685 | GND |
| Supply | TODO: voltage and current | Buck converter | IN+ / IN- |
| Buck converter | OUT- | PCA9685 | V+ terminal GND |
| 1000 uF capacitor | + (TODO: voltage rating) | PCA9685 | V+ |
| 1000 uF capacitor | - | PCA9685 | GND |
| Uno | 5V (check your HC-05 board) | HC-05 | VCC |
| Uno | GND | HC-05 | GND |
| HC-05 RXD junction | 2k | Uno | GND |

## Power notes
- The 1000 uF capacitor is polarised: connect + to V+.
- The D3 divider is 1k from D3 to RXD and 2k from RXD to GND.
