# v1 Passive Tap — Breadboard / Stripboard Prototype

**Ride-proven hand-wired prototype** of the Echenon v1 Passive Tap circuit. This is the physically built, console-installed build currently running live EX-3 rides while the [Carvera Air CNC board](../carvera/README.md) is in active fabrication/testing and the [JLCPCB SMD board](../jlcpcb/README.md) awaits its first test order.

- **Circuit, pin map, schematics & pre-power multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Phase 0 breadboard observer rig:** [docs/hardware_specification.md §5](../../../../../docs/hardware_specification.md#5-phase-01--breadboard-observer-pr-01-pr-02)
- **Console jumper cables (if using locking headers):** [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Bill of Materials:** [BOM.md](BOM.md)
- **Commissioning (flash, WiFi, calibration, OTA):** [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md)

---

## Perfboard / Stripboard Build Photos & Layout (`70 × 50 mm`)

| Completed Board & Full Pigtails | Installed Live on EX-3 |
|---|---|
| <img src="../../../../../docs/assets/stripboard-pigtails.jpg" alt="Hand-wired Echenon v1 stripboard prototype with full inline 9-pin and 3-pin console pigtails" width="360" /> | <img src="../../../../../docs/assets/stripboard-installed-live.jpg" alt="Echenon v1 stripboard prototype plugged inline live into the EX-3 console harnesses" width="340" /> |
| <sub><em>Completed stripboard with full 9-pin and 3-pin inline console pigtails.</em></sub> | <sub><em>Running live inline on the EX-3 (powered from bike `+9 V`, zero cut wires).</em></sub> |

| Routing Close-Up (`U1` Seated) | Pre-Power Stage (`U1` Unseated) |
|---|---|
| <img src="../../../../../docs/assets/stripboard-closeup.jpg" alt="Close-up of the hand-wired Echenon v1 stripboard prototype showing neat yellow and orange solid-core routing" width="380" /> | <img src="../../../../../docs/assets/stripboard-workbench.jpg" alt="Echenon v1 stripboard prototype on soldering mat with Waveshare ESP32-S3-Nano unseated for multimeter verification" width="380" /> |
| <sub><em>Close-up of the solid-core signal routing, resistors, caps, and headers.</em></sub> | <sub><em>Board before seating <code>U1</code> — complete all multimeter checks in <code>CIRCUIT_DESIGN.md §4</code> at this stage.</em></sub> |

![Echenon v1 Passive Tap Board Layout](v1-passive-tap-layout.png)

*Left-to-right layout on the perfboard:*
1. **Waveshare ESP32-S3-Nano (`U1`)** socketed in `J5`, with `VIN` fed via the `+9 V` interlock switch/jumper (`SW0`, which must be open/removed before a USB-C cable is plugged in) and `GND` tied to the common ground rail.
2. **Main 9-Pin Harness Tap Bank (`J1 ↔ J2`, 7 signal columns left-to-right):**
   - **Cadence (`Grey` → `A3`, `Orange` → `D2`):** 2× `4.7 kΩ` series resistors (`RS4`, `RS5`) with 2× `100 nF` capacitors (`C1_1`, `C1_2`) from the **ESP32 GPIO side** to the bottom `GND` rail.
   - **Potentiometer (`Green` → `A2`, `Yellow` → `A1`, `Blue` → `A0`):** 3× `22 kΩ` series resistors (`RS3`, `RS2`, `RS1`).
   - **Motor Sense (`Black` → `D4`, `Red` → `D3`):** 2× `30 kΩ` series resistors (`R2a`, `R1a`) to the GPIO tap row, with 2× `10 kΩ` resistors (`R2b`, `R1b`) from the GPIO tap row to the bottom `GND` rail (`÷4` divider).
3. **Encoder 3-Pin Harness Tap Bank (`J3 ↔ J4`, 3 columns on the right — `Black` → `D5`, `Yellow/Orange` → `D7`, `Red` → `D6`):** 3× `4.7 kΩ` series resistors (`RS6`, `RS8`, `RS7`) with 3× `100 nF` capacitors (`C1_3`, `C1_5`, `C1_4`) from the **ESP32 GPIO side** to the bottom `GND` rail.

After soldering, complete every unpowered and live unseated-`U1` check in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated) before seating the Nano.
