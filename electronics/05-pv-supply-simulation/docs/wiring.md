# Wiring

```mermaid
flowchart LR
  n0["PV model"] ---|"V, I to inputs"| n1["MPPT loop"]
  n1["MPPT loop"] ---|"voltage reference to operating point"| n0["PV model"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| PV model | V, I | MPPT loop | inputs |
| MPPT loop | voltage reference | PV model | operating point |
