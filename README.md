# Arduino Solar Tracker (3V/0.3W Panel) – Angle-Scan MPPT Helper

A compact Arduino project that **tracks the sun by scanning the servo angle** and locking onto the position that maximizes the **panel voltage** (a simple MPPT-like approach suitable for a small 3 V / 0.3 W panel). The firmware periodically re‑checks performance and re‑searches when the harvested voltage drops below a threshold.

> Specs, wiring, and example data are informed by the attached project notes. fileciteturn0file0

---

## Features

- Full 0–180° **angle scan** to locate the best illumination.
- **Drop detection** (e.g., clouds/shadows) triggers a re‑scan.
- **Median/mean filtered** analog sampling for stable readings.
- **CSV serial output** for logging (`angle,voltage,timestamp_ms`).
- Works with **3 V / 0.3 W** epoxy-encapsulated panel; no divider required.
- Clean, readable code with clear constants.

---

## Hardware

| Item | Example | Notes |
|---|---|---|
| Microcontroller | Arduino Uno/Nano | Any 5 V compatible board with `A0` + PWM pin |
| Solar panel | 3.0 V, 0.3 W | ~100 mA, epoxy; Vmp ≈ 3.0 V |
| Servo | SG90 / 9g servo | Signal on **D9**, **external 5 V** supply recommended |
| Capacitor | **100 µF** electrolytic | Across 5 V and GND to tame servo transients |
| Wiring | Common GND | Panel − and servo GND must be common with Arduino |

**Pinout**

- Panel **+** → `A0`  
- Panel **−** → `GND`  
- Servo **signal** → `D9`  
- Servo **V+** → external **5 V**  
- **100 µF** cap between **5 V** and **GND**

> With a 3 V panel you typically **do not need a voltage divider** for `A0` on 5 V Arduinos. Confirm with a DMM that open‑circuit voltage stays ≤5 V. fileciteturn0file0

---

## Firmware

- File: `SolarTracker.ino` (included in this repo release)  
- Key parameters (can be tuned in code):
  - `CHECK_INTERVAL_MS` = **5000** (recheck every 5 s)
  - `DROP_THRESHOLD` = **0.75** (re‑scan if < 75% of max)
  - `STEP_DEG` = **2°** (scan resolution)
  - `PANEL_MAX_VOLTAGE` = **3.0 V** (calibration for ADC scaling)

### Build & Upload

1. Open **Arduino IDE** → load `SolarTracker.ino`.
2. Select your board/port → **Upload**.
3. Open **Serial Monitor** (9600 baud) to see CSV logs.

---

## Operation

- On boot, the tracker performs a full scan (0–180°) and locks to the **best angle**.
- Every `CHECK_INTERVAL_MS`, it samples the current voltage; if it has dropped below `DROP_THRESHOLD × maxVoltage`, it performs a **new scan**.
- Logs appear as human‑readable messages plus CSV lines you can pipe to a file.

---

## Example Results

A small excerpt from measurements (illumination ≈ 1000 lux):

| Angle (°) | Voltage (V) | Power (mW) |
|---:|---:|---:|
| 150 | 1.39 | 139 |
| 152 | 1.37 | 137 |
| 174 | 1.46 | 146 |
| 176 | 1.45 | 145 |
| 178 | 1.38 | 138 |
| 180 | 1.45 | 145 |

> See `results.csv` and `RESULTS.md` for full context and quick energy math derived from the notes. fileciteturn0file0

---

## Safety & Notes

- Always power the **servo from a separate 5 V rail** (shared GND). Avoid pulling servo current from the Arduino 5 V pin.
- Add the **100 µF** decoupling capacitor near the servo header.
- If your panel can exceed 5 V open‑circuit, add a **divider** (e.g., 100 kΩ : 68 kΩ) to protect the ADC.

---

## License

MIT 

---

## Acknowledgements

Thanks to the original test notes and measurements that inspired this build. fileciteturn0file0
