# Wiring

```mermaid
flowchart LR
  n0["ESP32"] ---|"GPIO25 via 330 ohm to pin 1 anode"| n1["PC817"]
  n0["ESP32"] ---|"GND to pin 2 cathode"| n1["PC817"]
  n2["12V supply"] ---|"+ via 4.7k to pin 4 collector (output)"| n1["PC817"]
  n2["12V supply"] ---|"GND to pin 3 emitter"| n1["PC817"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| ESP32 | GPIO25 via 330 ohm | PC817 | pin 1 anode |
| ESP32 | GND | PC817 | pin 2 cathode |
| 12V supply | + via 4.7k | PC817 | pin 4 collector (output) |
| 12V supply | GND | PC817 | pin 3 emitter |
