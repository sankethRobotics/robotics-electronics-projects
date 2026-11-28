# Wiring

```mermaid
flowchart LR
  n0["Solar panel"] ---|"+ / - to IN+ / IN-"| n1["TP4056"]
  n1["TP4056"] ---|"B+ / B- to + / -"| n2["18650 cell"]
  n1["TP4056"] ---|"OUT+ via switch / OUT- to VIN+ / VIN-"| n3["MT3608"]
  n3["MT3608"] ---|"VOUT+ / VOUT- to 5V / GND"| n4["Load"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Solar panel | + / - | TP4056 | IN+ / IN- |
| TP4056 | B+ / B- | 18650 cell | + / - |
| TP4056 | OUT+ via switch / OUT- | MT3608 | VIN+ / VIN- |
| MT3608 | VOUT+ / VOUT- | Load | 5V / GND |
