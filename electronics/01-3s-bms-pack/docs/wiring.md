# Wiring

```mermaid
flowchart LR
  n0["Cell 1"] ---|"negative to B-"| n1["BMS"]
  n2["Cell 1 positive / Cell 2 negative"] ---|"junction to B1"| n1["BMS"]
  n3["Cell 2 positive / Cell 3 negative"] ---|"junction to B2"| n1["BMS"]
  n4["Cell 3"] ---|"positive to B+"| n1["BMS"]
  n5["XL4015"] ---|"OUT+ / OUT- to P+ / P- (or the charge terminals marked on your board)"| n1["BMS"]
  n1["BMS"] ---|"P+ via fuse and switch, P- to + / -"| n6["Load"]
```

| From | Pin | To | Pin |
|---|---|---|---|
| Cell 1 | negative | BMS | B- |
| Cell 1 positive / Cell 2 negative | junction | BMS | B1 |
| Cell 2 positive / Cell 3 negative | junction | BMS | B2 |
| Cell 3 | positive | BMS | B+ |
| XL4015 | OUT+ / OUT- | BMS | P+ / P- (or the charge terminals marked on your board) |
| BMS | P+ via fuse and switch, P- | Load | + / - |
