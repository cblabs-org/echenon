# v1 Passive Tap — Breadboard / Stripboard Prototype

**Ride-proven hand-wired prototype** of the Echenon v1 Passive Tap circuit. This is the physically built, console-installed build currently running live EX-3 rides while the [Carvera Air CNC board](../carvera/README.md) is in active fabrication/testing and the [JLCPCB SMD board](../jlcpcb/README.md) awaits its first test order.

- **Circuit, pin map, schematics & pre-power multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Phase 0 breadboard observer rig:** [docs/hardware_specification.md §5](../../../../../docs/hardware_specification.md#5-phase-01--breadboard-observer-pr-01-pr-02)
- **Console jumper cables (if using locking headers):** [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Bill of Materials:** [BOM.md](BOM.md)
- **Commissioning (flash, WiFi, calibration, OTA):** [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md)

---

## Perfboard / Stripboard Layout (`70 × 50 mm`)

![Echenon v1 Passive Tap Board Layout](v1-passive-tap-layout.png)

*Left-to-right layout on the perfboard:*
1. **Waveshare ESP32-S3-Nano (`U1`)** socketed in `J5`, with `VIN` fed via the `+9 V` interlock switch/jumper (`SW0`, which must be open/removed before a USB-C cable is plugged in) and `GND` tied to the common ground rail.
2. **Main 9-Pin Harness Tap Bank (`J1 ↔ J2`, 7 signal columns left-to-right):**
   - **Cadence (`Grey` → `A3`, `Orange` → `D2`):** 2× `4.7 kΩ` series resistors (`RS4`, `RS5`) with 2× `100 nF` capacitors (`C1_1`, `C1_2`) from the **ESP32 GPIO side** to the bottom `GND` rail.
   - **Potentiometer (`Green` → `A2`, `Yellow` → `A1`, `Blue` → `A0`):** 3× `22 kΩ` series resistors (`RS3`, `RS2`, `RS1`).
   - **Motor Sense (`Black` → `D4`, `Red` → `D3`):** 2× `30 kΩ` series resistors (`R2a`, `R1a`) to the GPIO tap row, with 2× `10 kΩ` resistors (`R2b`, `R1b`) from the GPIO tap row to the bottom `GND` rail (`÷4` divider).
3. **Encoder 3-Pin Harness Tap Bank (`J3 ↔ J4`, 3 columns on the right — `Black` → `D5`, `Yellow/Orange` → `D7`, `Red` → `D6`):** 3× `4.7 kΩ` series resistors (`RS6`, `RS8`, `RS7`) with 3× `100 nF` capacitors (`C1_3`, `C1_5`, `C1_4`) from the **ESP32 GPIO side** to the bottom `GND` rail.

After soldering, complete every unpowered and live unseated-`U1` check in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated) before seating the Nano.
