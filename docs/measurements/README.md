# Echenon Empirical Measurements & Verification Provenance

This directory preserves the empirical hardware, RF, calibration, physics-model, and release-verification evidence collected across all completed **v1 ("Passive")** phases of the Echenon programme.

## Phase Overview & Folder Mapping

The programme defines **8 phases (Phases 0–7)**: 6 for **v1 Passive** (all collected) and 2 for **v2 Active Intercept** (future). Because **Phase 1 (`PR-02` calibration rig & 320-point sweep)** was executed chronologically after **Phase 2 (`PR-03` BLE relay)**, its artifacts live alongside Phase 3/4/7 reports under `phase3/`. The files are kept in place so existing cross-references remain intact.

| Phase | Release | PR(s) | Scope | Location |
|---|---|---|---|---|
| **Phase 0** | `v1` | `PR-01` | Passive electrical & sensor characterization (13/13 register rows: motor drive, current, cam revolution, pot linearity, cadence edge scope captures, PCNT encoder, fault tolerance, `VIN` tolerance, power-on capture) | [`phase0/README.md`](phase0/README.md) (`A01`–`A13`, `B01`–`B05`, CSV captures & oscilloscope PNGs) |
| **Phase 1** | `v1` | `PR-02` | Automated calibration rig (`C01`–`C04`), 320-point power sweep, and `Physics P3r` regression analysis backing [`../power-physics-model.md`](../power-physics-model.md) | [`phase3/README.md`](phase3/README.md) (`C01`–`C04`, [`phase3/evidence/sweep_20261024.csv`](phase3/evidence/sweep_20261024.csv), [`phase3/C07-20261024-power-regression-analysis.md`](phase3/C07-20261024-power-regression-analysis.md), `phase3/evidence/power_regression_analysis.xlsx`) |
| **Phase 2** | `v1` | `PR-03` | BLE HR strap relay & WiFi/BLE RF coexistence (`A12` ESP32 HR pairing, `BLE-0x3e` analysis, `t6-prime` HCI analysis, `WO3d` A/B/A′ runs, `WO5` strap acceptance & auto-reconnect re-run, `WO6` P12 coexistence) | `phase2/` *(raw phone bugreport dumps are excluded via `.gitignore`)* |
| **Phase 3** | `v1` | `PR-04a`, `PR-05` | Installed passive tap board ride validation & read-only FTMS (`0x1826`) broadcast verification | [`phase3/C08-20261024-ftms-verification.md`](phase3/C08-20261024-ftms-verification.md), [`phase3/evidence/pr04a-installed-ride-validation.md`](phase3/evidence/pr04a-installed-ride-validation.md) |
| **Phase 4** | `v1` | `PR-06`, `PR-14`, `PR-19`, `PR-21` | Session recording, TCX export, Strava/Intervals.icu/Wahoo multi-sink uploads, diagnostics & `.ride.gz` persistence | [`phase4/C09-20261026-session-strava-verification.md`](phase4/C09-20261026-session-strava-verification.md), [`pr14-hw-verification.md`](pr14-hw-verification.md), [`phase3/evidence/pr19-hardware-verification.md`](phase3/evidence/pr19-hardware-verification.md), [`phase3/evidence/pr21-wahoo-verification.md`](phase3/evidence/pr21-wahoo-verification.md) |
| **Phase 5** | `v2` | `PR-07`, `PR-10` | Active intercept board, motor control & encoder emulation *(future)* | Groundwork console dynamics documented in [`../digital-hardware-emulation-and-console-dynamics.md`](../digital-hardware-emulation-and-console-dynamics.md) |
| **Phase 6** | `v2` | `PR-08`, `PR-11`, `PR-12` | ERG / FTMS Control Point, HR-zone auto-resistance & standalone console-off mode *(future)* | — |
| **Phase 7** | `v1` | `PR-22`, `PR-23`, `PR-24`, `PR-27` | v1 polish, signed OTA (`BootMode::OtaMaintenance`) E2E, offline BLE / release readiness & bench stability soak | [`phase3/evidence/pr22-polish-verification.md`](phase3/evidence/pr22-polish-verification.md), [`phase3/evidence/pr23-ota-e2e-verification.md`](phase3/evidence/pr23-ota-e2e-verification.md), [`phase3/evidence/pr24-v1-release-readiness.md`](phase3/evidence/pr24-v1-release-readiness.md), [`phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`](phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md) |

## Key Reference Documents

- [`../ex3_specification.md`](../ex3_specification.md) — Stock Echelon EX-3 teardown & electrical profiles
- [`../hardware_specification.md`](../hardware_specification.md) — v1 passive tap & provisional v2 active circuit engineering reference
- [`../power-physics-model.md`](../power-physics-model.md) — `Physics P3r` derivation backed by `phase3/evidence/sweep_20261024.csv` and `tools/calibration-rig/ex3-default-power-table.csv`
- [`../encoder-resistance-analysis.md`](../encoder-resistance-analysis.md) — Early Phase 0 (`B02`/`B03`) encoder & resistance bench analysis
- [`../digital-hardware-emulation-and-console-dynamics.md`](../digital-hardware-emulation-and-console-dynamics.md) — Quadrature synthesis, `75 ms` aliasing bug & bang-bang settle dynamics for v2
