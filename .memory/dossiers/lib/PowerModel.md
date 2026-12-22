# lib/PowerModel

## Invariants & contracts

### [docseed-02c56dbf] **Zero-Cadence Guard:** If $\text{cad} \le 0.0\text{f}$ (or non-finite), return $0.0\text{f}$ ($0\text{ W}$) immediately.
`invariant · kind: semantic · anchors: lib/PowerModel/PowerEngine.hpp · source_doc: docs/power-physics-model.md · evidence: doc:docs/power-physics-model.md`

### [docseed-49cb262b] **Cam Follower Displacement ($u$):** $$u = 1.0\text{f} - \cosf(2.635447\text{f} \cdot \tilde{p})$$
`invariant · kind: semantic · anchors: lib/PowerModel/PowerEngine.hpp · source_doc: docs/power-physics-model.md · evidence: doc:docs/power-physics-model.md`

### [docseed-80c8c5b6] **Output Clamping:** Clamp $P$ to $[0.0\text{f}, 2000.0\text{f}]$ (`uint16_t` rounded watts for FTMS / BLE / UI telemetry, plus `float` watts for internal filtering).
`invariant · kind: semantic · anchors: lib/PowerModel/PowerEngine.hpp · source_doc: docs/power-physics-model.md · evidence: doc:docs/power-physics-model.md`

### [docseed-81978d11] **Normalized Cam Position ($\tilde{p} \in [0.0, 1.0]$):** Computed directly from the unrounded EMA float wiper $w$ (`ResistanceSensor::getFilteredWiperFloat()`) and the OLS-calibrated linear endpoints $[\text{pot}_{\min}, \text{pot}_{\max}]$ (`CalibrationWizard::fitLinearEndpoints`): $$\tilde{p} = \text{clamp}\!\left(\frac{w - \text{pot}_{\min}}{\text{pot}_{\max} - \text{pot}_{\min}},\; 0.0\tex...
`invariant · kind: semantic · anchors: lib/PowerModel/PowerEngine.hpp · source_doc: docs/power-physics-model.md · evidence: doc:docs/power-physics-model.md`

### [docseed-9bd6e106] **Kloss Eddy-Current + Friction Power ($P$):** $$r = \frac{\text{cad}}{\text{cad}_c}, \qquad P_{\text{eddy}} = A \cdot \expf(\beta \cdot u) \cdot \frac{\text{cad}^2}{1.0\text{f} + r^2}$$ $$P = P_{\text{eddy}} + c_{\text{fric}} \cdot \text{cad}$$
`invariant · kind: semantic · anchors: lib/PowerModel/PowerEngine.hpp · source_doc: docs/power-physics-model.md · evidence: doc:docs/power-physics-model.md`
