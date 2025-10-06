# Measurement Results & Quick Analysis

This repository includes a sample `results.csv` with a short excerpt of measured points taken at ~1000 lux. Values are illustrative for the tracker behavior.

> Source notes for specs and excerpts. fileciteturn0file0

## Excerpt

| Angle (°) | Voltage (V) | Power (mW) |
|---:|---:|---:|
| 150 | 1.39 | 139 |
| 152 | 1.37 | 137 |
| 174 | 1.46 | 146 |
| 176 | 1.45 | 145 |
| 178 | 1.38 | 138 |
| 180 | 1.45 | 145 |

Raw CSV: see [`results.csv`](./results.csv).

## Simple Daily Energy Math

- Effective power (tracked): **≈ 0.28 W**  
- Example sun hours: **8 h**  
- Harvested energy: `0.28 W × 8 h = 2.24 Wh`  

Servo overhead (example): `0.05 A × 5 V × 1 h = 0.25 Wh`  
**Net surplus ≈ 1.99 Wh** (illustrative). fileciteturn0file0

_Last updated: 2025-10-06T12:17:25Z_
