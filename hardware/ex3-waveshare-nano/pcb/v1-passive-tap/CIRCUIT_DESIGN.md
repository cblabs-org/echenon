# Echenon v1 Passive Tap — Circuit Design & Verification (`DR-1`)

**Canonical electrical design, pin map, schematics, pre-power multimeter checklist, and known hardware limitations for all v1 Passive Tap builds** ([`carvera/`](carvera/README.md), [`jlcpcb/`](jlcpcb/README.md), and [`breadboard-stripboard/`](breadboard-stripboard/README.md)).

*Authoritative firmware pin definitions live in [`board.h`](../../board.h). For oscilloscope evidence, impedance derivation, and future v2 Active MITM notes, see [`docs/hardware_specification.md`](../../../../docs/hardware_specification.md) and [`docs/ex3_specification.md`](../../../../docs/ex3_specification.md).*

---

> [!CAUTION]
> ### ⚡ CRITICAL POWER INTERLOCK (`SW0`): `+9 V VIN` OR `USB-C` — NEVER BOTH SIMULTANEOUSLY
>
> The Echenon v1 Passive Tap Board powers the **Waveshare ESP32-S3-Nano** (`U1`) directly from the bike's `+9 V DC` supply line (`J1` Pin 8, White) via the board's onboard **MP2322 `VIN` (6–21 V)** switching regulator. **No external buck converter is used in v1.**
>
> Install `SW0` (a mechanical SPDT switch or a `2.54 mm` 2-pin jumper header with pull-handle shunt) in series with the `+9 V` `VIN` feed, and follow this checklist strictly so **bike `+9 V VIN` and computer `USB-C` are NEVER connected at the same time**:
>
> #### Bench / USB-C Flashing Checklist (`VIN` OFF → `USB-C` ON)
> 1. **STOP** and verify the bike's 9 V wall adapter is unplugged **or** `SW0` is **OPEN / removed** (USB / `VIN-OFF`, disconnecting `J1-8` `+9 V` from `U1 VIN`).
> 2. Verify with a multimeter that `U1 VIN` is isolated from `J1-8`.
> 3. **Only now** plug the USB-C cable from your computer into the Waveshare ESP32-S3-Nano.
>
> #### Bike Riding / Normal Operation Checklist (`USB-C` OFF → `VIN` ON)
> 1. **Unplug the USB-C cable completely** from the Waveshare ESP32-S3-Nano (`U1`).
> 2. Verify no USB cable is attached to `U1`.
> 3. Close/fit `SW0` (**BIKE / `VIN-ON`**, connecting `J1-8` `+9 V` to `U1 VIN`) and plug in the bike's 9 V power adapter.

---

## 1. Architecture (v1 Passive Tap)

The **v1 Passive Tap Board** is a non-destructive, inline pass-through harness board that installs inside the Echelon EX-3 handlebar console housing between two factory connectors:

1. **Main 9-pin Molex SL loom (`J1` ↔ `J2`, `2.54 mm` pitch):** Passes all 9 conductors straight through between the lower bike frame and the stock console PCB while tapping high-impedance sense lines for the resistance potentiometer, cadence reed switch, and motor drive voltage. *(Historically referred to as JST-SM in early docs; confirmed from teardown photos as **Molex SL Series** — `171971-0009` header / `50-57-9409` plug.)*
2. **Handlebar 3-pin XHB encoder loom (`J3` ↔ `J4`, `2.50 mm` pitch):** Passes all 3 rotary encoder wires straight through from the red resistance knob to the stock console PCB while tapping quadrature channels A/B (`PCNT`) and the `3.3 V` reference monitor. *(Early docs/BOMs misidentified this connector as `JST XA`; bench fit-testing against the EX-3 console confirmed **XHB** — `2.50 mm` pitch with central locking buckle/latch and no outer corner feet, e.g. **HCTL `HC-XHB-3A`** header / **`HC-XHB-3Y`** plug; **NOT** `JST XA` and **NOT** unlatched `JST XH`. Identical `2.50 mm` PCB footprint.)*

### Key Architectural Properties
- **Zero factory wire cutting:** Unplugging the tap board and reconnecting the factory plugs restores the bike to 100% stock hardware.
- **High-impedance, zero-bias observation:** Every signal tap uses a series protection resistor (`22 kΩ` on potentiometer DC lines, `4.7 kΩ + 100 nF` low-pass filter on cadence/encoder lines, and `30 kΩ / 10 kΩ` ÷4 dividers on motor lines). All ESP32-S3 GPIO pins are configured as inputs with **no internal pull-up or pull-down resistors**, ensuring the board never back-powers or loads the stock console.
- **Passive / read-only in v1:** The stock Echelon console retains full control of the resistance motor. Echenon computes calibrated power (Watts), cadence (RPM), resistance level (1–32), and heart-rate relay telemetry, broadcasting via **BLE FTMS (`0x1826`)**, the **Live Ride Web UI (`/ride`)**, and post-ride cloud uploads.

| Stock Console Connectors (Rear PCB) | 9-Pin Molex SL & 3-Pin XHB Harness |
|---|---|
| ![Console PCB sockets](../../../../docs/echelon-teardown/attachments/image_cabf0c.jpg) | ![9-pin and 3-pin connectors](../../../../docs/echelon-teardown/attachments/image_cac24b.jpg) |

> [!IMPORTANT]
> **Components NOT fitted in v1:**
> - **No external buck converter:** `U1` regulates `+9 V` directly via its onboard MP2322 on the `VIN` pin.
> - **No wiper capacitor (`C2`):** Not fitted on `GPIO 1`.
> - **No motor driver or standalone pull-ups:** Leave `GPIO 17`, `GPIO 43` (UART0 TX), `GPIO 44` (UART0 RX), and all other unlisted `U1` pins **completely unconnected** with their header pads accessible for future expansion.

---

## 2. Complete Pin Map, Wire Colours & Tap Networks

All 12 harness conductors (`9` on `J1 ↔ J2`, `3` on `J3 ↔ J4`) pass straight through without cutting or splitting any wire.

### 2.1 Main 9-Pin Loom (`J1` Bike Frame ↔ `J2` Console PCB — Molex SL, `2.54 mm`)

| `J1`/`J2` Pin | Factory Wire Colour | Signal Name | Pass-Through (`J1` → `J2`) | Tap Component(s) | `U1` Waveshare Silkscreen | `U1` ESP32-S3 GPIO | Firmware Role (`board.h`) |
|---|---|---|---|---|---|---|---|
| **1** | **Red** | `MOTOR_POS` | Direct (`J1-1` → `J2-1`) | `R1a` (`30 kΩ` series) + `R1b` (`10 kΩ` to `GND`) | `D3` | **`GPIO 6`** | `PIN_MOTOR_SENSE_P` (ADC1 ÷4 sense, `ADC_ATTEN_DB_11`) |
| **2** | **Black** | `MOTOR_NEG` | Direct (`J1-2` → `J2-2`) | `R2a` (`30 kΩ` series) + `R2b` (`10 kΩ` to `GND`) | `D4` | **`GPIO 7`** | `PIN_MOTOR_SENSE_N` (ADC1 ÷4 sense, `ADC_ATTEN_DB_11`) |
| **3** | **Yellow** | `POT_REF_HI` *(0 V ref)* | Direct (`J1-3` → `J2-3`) | `RS2` (`22 kΩ` series) | `A1` | **`GPIO 2`** | `PIN_POT_HI` (ADC1 reference monitor, ~0 V) |
| **4** | **Blue** | `POT_WIPER` | Direct (`J1-4` → `J2-4`) | `RS1` (`22 kΩ` series) | `A0` | **`GPIO 1`** | `PIN_POT_WIPER` (ADC1 cam wiper position, ~0.13–1.07 V) |
| **5** | **Green** | `POT_REF_LO` *(1.67 V ref)* | Direct (`J1-5` → `J2-5`) | `RS3` (`22 kΩ` series) | `A2` | **`GPIO 3`** | `PIN_POT_LO` (ADC1 active ref monitor, ~1.67 V; strapping pin safe) |
| **6** | **Orange** | `CADENCE` | Direct (`J1-6` → `J2-6`) | `RS5` (`4.7 kΩ` series) + `C1` (`100 nF` to `GND` on GPIO side) | `D2` | **`GPIO 5`** | `PIN_CADENCE` (ADC1 / falling-edge reed switch pulse) |
| **7** | **Grey** | `CADENCE_RTN` | Direct (`J1-7` → `J2-7`) | `RS4` (`4.7 kΩ` series) + `C1` (`100 nF` to `GND` on GPIO side) | `A3` | **`GPIO 4`** | `PIN_CADENCE_RETURN` (ADC1 return monitor, 0 V) |
| **8** | **White** | `V9_SUPPLY` (`+9 V DC`) | Direct (`J1-8` → `J2-8`) | **`SW0` Interlock** (+ `D1` Schottky) | `VIN` | — *(Power)* | Feeds `U1` onboard MP2322 regulator (**NEVER connect to a GPIO!**) |
| **9** | **Brown** | `GND` | Direct (`J1-9` → `J2-9`) | Direct common ground bus | `GND` | — *(Ground)* | Common ground for `U1 GND`, `R1b`, `R2b`, and all 5× `C1` caps |

### 2.2 Handlebar Encoder 3-Pin Loom (`J3` Resistance Knob ↔ `J4` Console PCB — XHB, `2.50 mm`)

> [!NOTE]
> **Verified EX-3 Encoder Wire Colours:** On the 3-pin XHB locking connector (`J3`/`J4`, HCTL `HC-XHB-3A` / `HC-XHB-3Y`), **Orange *(or Yellow)* is the centre pin (`3.3 V` common reference)**, **Black is Left (`Ch A`)**, and **Red is Right (`Ch B`)**. Always verify pin 1 against the connector latch orientation before crimping or soldering.

| `J3`/`J4` Pin | Position | Factory Wire Colour | Signal Name | Pass-Through (`J3` → `J4`) | Tap Component(s) | `U1` Waveshare Silkscreen | `U1` ESP32-S3 GPIO | Firmware Role (`board.h`) |
|---|---|---|---|---|---|---|---|---|
| **1** | Left | **Black** | `ENC_CHA` | Direct (`J3-1` → `J4-1`) | `RS6` (`4.7 kΩ` series) + `C1` (`100 nF` to `GND` on GPIO side) | `D5` | **`GPIO 8`** | `PIN_KNOB_ENC_A` (Hardware `PCNT` quadrature input) |
| **2** | Centre | **Orange** *(or **Yellow**)* | `ENC_VCC` (`3.3 V`) | Direct (`J3-2` → `J4-2`) | `RS8` (`4.7 kΩ` series) + `C1` (`100 nF` to `GND` on GPIO side) | `D7` | **`GPIO 10`** | `PIN_KNOB_ENC_VCC` (ADC1 CH9 supply monitor, steady `3.3 V`) |
| **3** | Right | **Red** | `ENC_CHB` | Direct (`J3-3` → `J4-3`) | `RS7` (`4.7 kΩ` series) + `C1` (`100 nF` to `GND` on GPIO side) | `D6` | **`GPIO 9`** | `PIN_KNOB_ENC_B` (Hardware `PCNT` quadrature input) |

### 2.3 Reserved / Unconnected Pins on `U1`

| `U1` Silkscreen | `U1` ESP32-S3 GPIO | Status in v1 | Reason |
|---|---|---|---|
| `D8` | **`GPIO 17`** | **LEAVE UNCONNECTED** | Reserved for future expansion |
| `D1 (TX)` | **`GPIO 43`** | **LEAVE UNCONNECTED** | Reserved UART0 TX for future ANT+ module |
| `D0 (RX)` | **`GPIO 44`** | **LEAVE UNCONNECTED** | Reserved UART0 RX for future ANT+ module |

---

## 3. Circuit Schematic

> [!TIP]
> **Printable KiCad 10 Vector Schematics (ERC=0 / DRC=0):**
> - **Carvera r2 Schematic PDF:** [`carvera/previews/echenon_v1_passive_tap.pdf`](carvera/previews/echenon_v1_passive_tap.pdf) (full end-to-end EX-3 bike → tap board → console diagram)
> - **JLCPCB Schematic PDF:** [`jlcpcb/previews/echenon_v1_passive_tap_jlcpcb.pdf`](jlcpcb/previews/echenon_v1_passive_tap_jlcpcb.pdf)

### 3.1 Block & Signal Flow Diagram

```mermaid
flowchart LR
    subgraph Bike["Echelon EX-3 Frame & Handlebar"]
        J1["J1 (9-Pin Molex SL)<br/>From Lower Frame"]
        J3["J3 (3-Pin XHB)<br/>From Resistance Knob"]
    end

    subgraph TapBoard["Echenon v1 Passive Tap Board"]
        PT9["9-Wire Direct Pass-Through"]
        PT3["3-Wire Direct Pass-Through"]
        SW0["SW0 VIN Interlock<br/>(BIKE VIN-ON / USB VIN-OFF)"]
        DIV["R1a/R1b & R2a/R2b<br/>30 kΩ / 10 kΩ (÷4 Dividers)"]
        POT["RS1–RS3<br/>3× 22 kΩ Series"]
        RC["RS4–RS8 (5× 4.7 kΩ) +<br/>C1 ×5 (5× 100 nF to GND)"]
        U1["U1: Waveshare ESP32-S3-Nano<br/>(Socketed in J5)"]
    end

    subgraph Console["Stock EX-3 Console PCB"]
        J2["J2 (9-Pin Molex SL)"]
        J4["J4 (3-Pin XHB)"]
    end

    J1 --> PT9 --> J2
    J3 --> PT3 --> J4
    PT9 -- "Pin 8 White (+9 V)" --> SW0 -- "VIN (6–21 V)" --> U1
    PT9 -- "Pins 1–2 (Motor +/-)" --> DIV -- "GPIO 6, 7" --> U1
    PT9 -- "Pins 3–5 (Pot)" --> POT -- "GPIO 1, 2, 3" --> U1
    PT9 -- "Pins 6–7 (Cadence)" --> RC
    PT3 -- "Pins 1–3 (Encoder)" --> RC
    RC -- "GPIO 4, 5, 8, 9, 10" --> U1
```

### 3.2 Detailed Point-to-Point ASCII Schematic

> [!IMPORTANT]
> **Capacitor `C1 ×5` Placement Rule:** Each of the five `100 nF` ceramic capacitors (`C1_1–C1_5`) connects between the **ESP32 GPIO side** of its `4.7 kΩ` resistor (`RS4–RS8`) and `GND` (not the bike harness side). Together with the `4.7 kΩ` series resistor, this forms a $f_c \approx \frac{1}{2\pi \cdot 4700\,\Omega \cdot 100\,\text{nF}} \approx 338\,\text{Hz}$ low-pass filter and provides a low-impedance charge reservoir for the ESP32-S3 ADC sample-and-hold stage.

```
═══════════════════════════════════════════════════════════════════════════════════════
                 ECHENON v1 PASSIVE TAP BOARD — COMPLETE SCHEMATIC
═══════════════════════════════════════════════════════════════════════════════════════

1. POWER & INTERLOCK (J1 Pins 8–9, Straight Pass-Through to J2 Pins 8–9)
───────────────────────────────────────────────────────────────────────────────────────
                                           SW0 (Switch or 2-Pin Jumper)
J1-8 (White, +9 V) ───┬───────────────────► o  BIKE (VIN-ON / Jumper Fitted)
                      │                        \
                      │                         o───► [ D1 1N5819 / SS14 ] ───► U1 VIN (MP2322)
                      │
                      │                     o  USB (VIN-OFF / Jumper Removed)
                      └───► J2-8 (White, +9 V to Console)

USB-C Port on U1   ────────────────────────────────────────────────────► U1 VBUS
                            (NEVER plug USB-C in while SW0 is in BIKE / VIN-ON!)

J1-9 (Brown, GND)  ───┬───► J2-9 (Brown, GND to Console)
                      └───► COMMON GND BUS (U1 GND, R1b, R2b, C1_1–C1_5)


2. MOTOR SENSE ÷4 DIVIDERS (J1 Pins 1–2, Straight Pass-Through to J2 Pins 1–2)
───────────────────────────────────────────────────────────────────────────────────────
J1-1 (Red, Motor +)   ───┬───► J2-1 (Red, to Console)
                         └───► R1a (30 kΩ) ───┬───► U1 GPIO 6  (Silkscreen D3, ADC1)
                                              │
                                          R1b (10 kΩ)
                                              │
                                             GND

J1-2 (Black, Motor −) ───┬───► J2-2 (Black, to Console)
                         └───► R2a (30 kΩ) ───┬───► U1 GPIO 7  (Silkscreen D4, ADC1)
                                              │
                                          R2b (10 kΩ)
                                              │
                                             GND


3. POTENTIOMETER TAPS (J1 Pins 3–5, Straight Pass-Through to J2 Pins 3–5)
───────────────────────────────────────────────────────────────────────────────────────
J1-4 (Blue, Wiper)    ───┬───► J2-4
                         └───► RS1 (22 kΩ) ───────► U1 GPIO 1  (Silkscreen A0, ADC1)

J1-3 (Yellow, Ref 0V) ───┬───► J2-3
                         └───► RS2 (22 kΩ) ───────► U1 GPIO 2  (Silkscreen A1, ADC1)

J1-5 (Green, Ref 1.7V)───┬───► J2-5
                         └───► RS3 (22 kΩ) ───────► U1 GPIO 3  (Silkscreen A2, ADC1)


4. CADENCE & ENCODER RC TAPS (5× 4.7 kΩ Series + 5× 100 nF to GND on ESP32 GPIO Side)
───────────────────────────────────────────────────────────────────────────────────────
J1-7 (Grey, Cad Rtn)  ───┬───► J2-7
                         └───► RS4 (4.7 kΩ) ──┬───► U1 GPIO 4  (Silkscreen A3, ADC1)
                                              └───  C1_1 (100 nF) ───► GND

J1-6 (Orange, Cadence)───┬───► J2-6
                         └───► RS5 (4.7 kΩ) ──┬───► U1 GPIO 5  (Silkscreen D2, ADC1/ISR)
                                              └───  C1_2 (100 nF) ───► GND

J3-1 (Black, Enc Ch A)───┬───► J4-1
                         └───► RS6 (4.7 kΩ) ──┬───► U1 GPIO 8  (Silkscreen D5, PCNT)
                                              └───  C1_3 (100 nF) ───► GND

J3-3 (Red, Enc Ch B)  ───┬───► J4-3
                         └───► RS7 (4.7 kΩ) ──┬───► U1 GPIO 9  (Silkscreen D6, PCNT)
                                              └───  C1_4 (100 nF) ───► GND

J3-2 (Orange, Enc VCC)───┬───► J4-2
                         └───► RS8 (4.7 kΩ) ──┬───► U1 GPIO 10 (Silkscreen D7, ADC1 CH9)
                                              └───  C1_5 (100 nF) ───► GND


5. RESERVED / UNCONNECTED PINS ON U1
───────────────────────────────────────────────────────────────────────────────────────
U1 GPIO 17 (Silkscreen D8)      ──► NC (Unconnected)
U1 GPIO 43 (Silkscreen D1 / TX) ──► NC (Reserved for future ANT+ UART0)
U1 GPIO 44 (Silkscreen D0 / RX) ──► NC (Reserved for future ANT+ UART0)
═══════════════════════════════════════════════════════════════════════════════════════
```

---

## 4. Pre-Power Sanity Checks (CRITICAL — Perform With `U1` Unseated!)

> [!WARNING]
> **Do NOT insert the Waveshare ESP32-S3-Nano (`U1`) into socket `J5` and do NOT connect the board to the bike until every check below passes.** A misplaced `+9 V` wire on a `3.3 V` GPIO pin will permanently destroy the ESP32-S3 SoC.

### Step 1: Visual Inspection
- [ ] Inspect the solder side under magnification and good light. Confirm there are no solder bridges, copper whiskers, or stray wire strands between adjacent `2.54 mm` / `2.50 mm` pads.
- [ ] Confirm all 5× `C1` (`100 nF`) capacitors connect from the **ESP32 GPIO side** of `RS4–RS8` to `GND`.
- [ ] Confirm `D1` cathode band faces `U1 VIN` (square pad on Carvera r2, **`K`** silkscreen bar on JLCPCB).
- [ ] Confirm `GPIO 17` (`D8`), `GPIO 43` (`D1`), and `GPIO 44` (`D0`) socket pins have nothing soldered to them.

### Step 2: Unpowered Multimeter Continuity & Isolation Checks (`U1` Unseated, Bike Disconnected)
Set your digital multimeter (DMM) to continuity / resistance (Ω) mode:

- [ ] **Main Harness Pass-Through (`J1` ↔ `J2`):** Measure pin-to-pin from `J1-1` to `J2-1` through `J1-9` to `J2-9`. Every matching pair must read **`< 0.5 Ω`** (direct continuity).
- [ ] **Encoder Harness Pass-Through (`J3` ↔ `J4`):** Measure `J3-1` to `J4-1`, `J3-2` to `J4-2`, and `J3-3` to `J4-3`. Every matching pair must read **`< 0.5 Ω`**.
- [ ] **Adjacent-Pin Short Check:** Probe between adjacent pins on `J1` (`1–2`, `2–3`, ..., `8–9`) and on `J3` (`1–2`, `2–3`). Confirm **zero shorts** (`OL` / open circuit, except the expected `~40 kΩ` through `R1a+R1b` or `R2a+R2b` relative to `GND`).
- [ ] **Power Rail Short Check:** Probe between `J5` **`VIN`** and **`GND`**, and between `J5` **`3V3`** and **`GND`**. Both must read **`OL` (infinite resistance)**.
- [ ] **`SW0` Interlock Check:**
  - Set `SW0` to **USB / `VIN-OFF`** (jumper removed): Resistance between `J1-8` (White `+9 V`) and `J5 VIN` must read **`OL` (completely open)**.
  - Set `SW0` to **BIKE / `VIN-ON`** (jumper fitted): Continuity between `J1-8` and `J5 VIN` must read **`< 0.5 Ω`** (or `~0.2–0.35 V` forward drop in diode-test mode when `D1` Schottky is fitted).
  - Return `SW0` to **USB / `VIN-OFF`** before proceeding.

### Step 3: Tap Resistor & Voltage Divider Verification (`U1` Unseated)
Measure resistance (Ω) with your DMM:

| Measurement Point A | Measurement Point B | Expected DMM Reading | Verifies |
|---|---|---|---|
| `J1-1` (Red, Motor +) | `J5 GND` | **`40.0 kΩ ± 1%`** (`39.6–40.4 kΩ`) | `R1a` (`30 kΩ`) + `R1b` (`10 kΩ`) total series resistance |
| `J5 GPIO 6` (`D3`) | `J5 GND` | **`10.0 kΩ ± 1%`** (`9.9–10.1 kΩ`) | `R1b` lower leg of Motor + ÷4 divider |
| `J1-1` (Red, Motor +) | `J5 GPIO 6` (`D3`) | **`30.0 kΩ ± 1%`** (`29.7–30.3 kΩ`) | `R1a` upper leg of Motor + ÷4 divider |
| `J1-2` (Black, Motor −) | `J5 GND` | **`40.0 kΩ ± 1%`** (`39.6–40.4 kΩ`) | `R2a` (`30 kΩ`) + `R2b` (`10 kΩ`) total series resistance |
| `J5 GPIO 7` (`D4`) | `J5 GND` | **`10.0 kΩ ± 1%`** (`9.9–10.1 kΩ`) | `R2b` lower leg of Motor − ÷4 divider |
| `J1-2` (Black, Motor −) | `J5 GPIO 7` (`D4`) | **`30.0 kΩ ± 1%`** (`29.7–30.3 kΩ`) | `R2a` upper leg of Motor − ÷4 divider |
| `J1-4` (Blue) / `J1-3` (Yellow) / `J1-5` (Green) | `J5 GPIO 1` (`A0`) / `GPIO 2` (`A1`) / `GPIO 3` (`A2`) | **`22.0 kΩ ± 1%`** each | `RS1`, `RS2`, `RS3` potentiometer series resistors |
| `J1-7` / `J1-6` / `J3-1` / `J3-3` / `J3-2` | `J5 GPIO 4` / `5` / `8` / `9` / `10` | **`4.7 kΩ ± 1%`** each | `RS4–RS8` cadence & encoder series resistors |
| `J5 GPIO 4, 5, 8, 9, 10` | `J5 GND` | **`OL` (DC)** / **`100 nF`** (capacitance mode) | `C1_1–C1_5` capacitors open at DC, no shorted caps |

### Step 4: Live Bike Voltage Check With `U1` Still Unseated
1. Leave `U1` **out of socket `J5`**. Set `SW0` to **USB / `VIN-OFF`**.
2. Connect `J1`/`J2` and `J3`/`J4` inline inside the console housing and plug in the bike's 9 V wall adapter. Confirm the stock console boots normally (beep + LED).
3. With your DMM in DC Volts (`V DC`) mode (black probe on `J5 GND`):
   - Probe `J5 VIN` with `SW0` in **USB / `VIN-OFF`**: must read **`0.00 V`**.
   - Switch/fit `SW0` to **BIKE / `VIN-ON`** and probe `J5 VIN`: must read **`+8.5 V to +9.5 V`** (`~0.2–0.35 V` lower when `D1` is fitted).
   - Probe every GPIO socket pin on `J5` (`GPIO 1` through `GPIO 10`): confirm **every single pin reads between `0.0 V` and `3.3 V`** (never `9 V`!).
4. Unplug the bike's 9 V power supply and set `SW0` back to **USB / `VIN-OFF`**.

---

## 5. Known v1 Limitations

1. **Passive Read-Only Tap (No BLE FTMS ERG / SIM Motor Control):**
   - The v1 hardware does **not** split the motor wires or include an H-bridge driver. You adjust resistance manually using the bike's red handlebar knob while Echenon broadcasts live power (W) and cadence (RPM) over BLE FTMS (`0x1826`) and relays heart rate (`0x180D`). Active motor control (`ERG` / `SIM` modes) is reserved for the future **v2 Active Intercept Board (DR-2)**.
2. **Stock Echelon Console Retains Motor Control (Including Stock Power-Off Quirk):**
   - Because the stock console drives the motor directly in v1, the factory EX-3 console firmware behaviour remains unchanged — including the known stock EX-3 quirk where powering down or resetting the console when parked above Level 1 can cause the console to misindex its internal step counter. Echenon's firmware automatically detects out-of-range potentiometer travel (runaway detection) and surfaces a warning in the portal, but v1 passive hardware cannot physically interrupt the console's motor wires. **Best practice:** return the resistance knob to **Level 1** before unplugging the bike after a ride.
3. **Target Hardware Scope:**
   - Verified specifically on the **Echelon EX-3** (`ECHEX-3` / `S1001O-A03` console PCB) with the **Waveshare ESP32-S3-Nano** (`ESP32-S3R8`, 16 MB Flash / 8 MB OPI PSRAM).
