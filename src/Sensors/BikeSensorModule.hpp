#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Sensors/BikeSensorModule.hpp
 * Description: ITickable sensor acquisition, power/level calculation, runaway detection, and telemetry fan-out module.
 */

#include "interfaces/ITickable.hpp"
#include "Sensors/CadenceSensor.hpp"
#include "Sensors/ResistanceSensor.hpp"
#include "PowerModel/LevelMapping.hpp"
#include "PowerModel/PowerEngine.hpp"
#include "SignalMath/RunawayDetector.hpp"

#include <cstdint>

namespace echenon {

class CalibrationWizard;
class DiagnosticsModule;
class LiveFeed;

#ifdef WITH_FTMS
class FTMSServer;
#endif

#ifdef WITH_SESSION
class SessionManager;
#endif

#ifdef WITH_BLE
class HRMClient;
#endif

#ifdef WITH_CALIBRATION_RIG
class CalibrationRig;
#endif

/**
 * @brief Owns core bike sensors, PowerEngine, and RunawayDetector.
 *
 * Performs hardware initialization strictly in begin() (called from setup()),
 * computes telemetry each tick(), and fans updates out to optional peer modules.
 */
class BikeSensorModule : public ITickable {
public:
    BikeSensorModule() = default;
    ~BikeSensorModule() override = default;

    // --- Lifecycle ---
    /// Initialize cadence/resistance sensor hardware and load default power model.
    void begin();

    // --- ITickable ---
    /// Advance sensors, compute power/levels, check runaway, and push telemetry to peers.
    void tick(uint32_t currentMillis) override;

    // --- Dependency Injection (non-owning) ---
    /// Inject the CalibrationWizard used for fitted potentiometer-to-level mapping.
    void setCalibrationWizard(CalibrationWizard* wizard) { _calibrationWizard = wizard; }
    /// Inject the DiagnosticsModule used for runaway alerts and wall-clock epoch lookup.
    void setDiagnosticsModule(DiagnosticsModule* diag) { _diagnostics = diag; }
    /// Inject the WebSocket LiveFeed broadcaster.
    void setLiveFeed(LiveFeed* liveFeed) { _liveFeed = liveFeed; }

#ifdef WITH_FTMS
    /// Inject the FTMSServer instance for BLE telemetry updates.
    void setFTMSServer(FTMSServer* server) { _ftmsServer = server; }
#endif

#ifdef WITH_SESSION
    /// Inject the SessionManager instance for live ride recording.
    void setSessionManager(SessionManager* sm) { _sessionManager = sm; }
#endif

#ifdef WITH_BLE
    /// Inject the HRMClient instance for live heart-rate and BLE contact state.
    void setHRMClient(HRMClient* hrmClient) { _hrmClient = hrmClient; }
#endif

#ifdef WITH_CALIBRATION_RIG
    /// Inject the automated CalibrationRig ticked alongside the resistance sensor.
    void setCalibrationRig(CalibrationRig* rig) { _calibrationRig = rig; }
#endif

    // --- Owned Sub-Components ---
    /// Return mutable reference to the reed-switch cadence sensor.
    CadenceSensor& cadenceSensor() { return _cadenceSensor; }
    /// Return const reference to the reed-switch cadence sensor.
    const CadenceSensor& cadenceSensor() const { return _cadenceSensor; }

    /// Return mutable reference to the potentiometer resistance sensor.
    ResistanceSensor& resistanceSensor() { return _resistanceSensor; }
    /// Return const reference to the potentiometer resistance sensor.
    const ResistanceSensor& resistanceSensor() const { return _resistanceSensor; }

    /// Return mutable reference to the PowerEngine instance.
    PowerEngine& powerEngine() { return _powerEngine; }
    /// Return const reference to the PowerEngine instance.
    const PowerEngine& powerEngine() const { return _powerEngine; }

    /// Return mutable reference to the stock RunawayDetector.
    RunawayDetector& runawayDetector() { return _runawayDetector; }
    /// Return const reference to the stock RunawayDetector.
    const RunawayDetector& runawayDetector() const { return _runawayDetector; }

    // --- Telemetry Accessors ---
    /// Return the current crank cadence in RPM.
    float getCadenceRPM() const { return _cadenceSensor.getRPM(); }
    /// Return the latest computed power output in watts.
    float getPowerWatts() const { return _powerEngine.getLastPower(); }
    /// Return the filtered 12-bit potentiometer wiper ADC reading.
    uint16_t getFilteredWiper() const { return _resistanceSensor.getFilteredWiper(); }
    /// Return the current normalized cam position p̃ in [0.0, 1.0].
    float getNormalizedPosition() const;
    /// Return the current continuous Echelon resistance level in [1.0, 32.0].
    float getContinuousLevel() const;
    /// Return the current integer Echelon resistance level in [1..32].
    uint8_t getEchelonLevel() const;
    /// Return the current FTMS internal resistance level in [0..255].
    uint8_t getInternalLevel() const;

private:
    CadenceSensor _cadenceSensor;
    ResistanceSensor _resistanceSensor;
    PowerEngine _powerEngine;
    RunawayDetector _runawayDetector;

    CalibrationWizard* _calibrationWizard = nullptr;
    DiagnosticsModule* _diagnostics = nullptr;
    LiveFeed* _liveFeed = nullptr;

#ifdef WITH_FTMS
    FTMSServer* _ftmsServer = nullptr;
#endif

#ifdef WITH_SESSION
    SessionManager* _sessionManager = nullptr;
#endif

#ifdef WITH_BLE
    HRMClient* _hrmClient = nullptr;
#endif

#ifdef WITH_CALIBRATION_RIG
    CalibrationRig* _calibrationRig = nullptr;
#endif
};

} // namespace echenon
