#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Sensors/BikeSensorModule.hpp
 * Description: ITickable sensor acquisition, power/level calculation, runaway detection, and telemetry fan-out module.
 *
 * Exported Classes:
 * - BikeSensorModule: Owns core bike sensors, PowerEngine, and RunawayDetector
 *
 *   Lifecycle:
 *   - BikeSensorModule() / ~BikeSensorModule(): Default lifecycle
 *   - begin():                                  Initialize sensors and load default power model
 *
 *   Own Public API:
 *   - setCalibrationWizard() / setDiagnosticsModule() / setLiveFeed(): Core peer injection
 *   - setFTMSServer() / setSessionManager() / setHRMClient() / setCalibrationRig(): Optional peer injection
 *   - cadenceSensor() / resistanceSensor():     Access owned sensor drivers
 *   - powerEngine() / runawayDetector():        Access owned power model and runaway detector
 *   - getCadenceRPM() / getPowerWatts():        Instantaneous cadence and power accessors
 *   - getFilteredWiper() / getNormalizedPosition(): Filtered ADC and normalized cam position
 *   - getContinuousLevel() / getEchelonLevel() / getInternalLevel(): Resistance level accessors
 *
 *   ITickable:
 *   - tick():                                   Advance sensors, compute power, detect runaway, fan out telemetry
 *   - getTickName():                            Return module name for diagnostics ("BikeSensorModule")
 */

#include "AppFoundation.h"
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
    /** @brief Default constructor. */
    BikeSensorModule() = default;
    /** @brief Default destructor. */
    ~BikeSensorModule() override = default;

    // --- Lifecycle ---
    /** @brief Initialize cadence/resistance sensor hardware and load default power model. */
    void begin();

    // --- ITickable ---
    /** @brief Advance sensors, compute power/levels, check runaway, and push telemetry to peers. */
    void tick(uint32_t currentMillis) override;
    /** @brief Return static module name for ITickable diagnostics. */
    const char* getTickName() const override { return "BikeSensorModule"; }

    // --- Dependency Injection (non-owning) ---
    /** @brief Inject the CalibrationWizard used for fitted potentiometer-to-level mapping. */
    void setCalibrationWizard(CalibrationWizard* wizard) { _calibrationWizard = wizard; }
    /** @brief Inject the DiagnosticsModule used for runaway alerts and wall-clock epoch lookup. */
    void setDiagnosticsModule(DiagnosticsModule* diag) { _diagnostics = diag; }
    /** @brief Inject the WebSocket LiveFeed broadcaster. */
    void setLiveFeed(LiveFeed* liveFeed) { _liveFeed = liveFeed; }

#ifdef WITH_FTMS
    /** @brief Inject the FTMSServer instance for BLE telemetry updates. */
    void setFTMSServer(FTMSServer* server) { _ftmsServer = server; }
#endif

#ifdef WITH_SESSION
    /** @brief Inject the SessionManager instance for live ride recording. */
    void setSessionManager(SessionManager* sm) { _sessionManager = sm; }
#endif

#ifdef WITH_BLE
    /** @brief Inject the HRMClient instance for live heart-rate and BLE contact state. */
    void setHRMClient(HRMClient* hrmClient) { _hrmClient = hrmClient; }
#endif

#ifdef WITH_CALIBRATION_RIG
    /** @brief Inject the automated CalibrationRig ticked alongside the resistance sensor. */
    void setCalibrationRig(CalibrationRig* rig) { _calibrationRig = rig; }
#endif

    // --- Owned Sub-Components ---
    /** @brief Return mutable reference to the reed-switch cadence sensor. */
    CadenceSensor& cadenceSensor() { return _cadenceSensor; }
    /** @brief Return const reference to the reed-switch cadence sensor. */
    const CadenceSensor& cadenceSensor() const { return _cadenceSensor; }

    /** @brief Return mutable reference to the potentiometer resistance sensor. */
    ResistanceSensor& resistanceSensor() { return _resistanceSensor; }
    /** @brief Return const reference to the potentiometer resistance sensor. */
    const ResistanceSensor& resistanceSensor() const { return _resistanceSensor; }

    /** @brief Return mutable reference to the PowerEngine instance. */
    PowerEngine& powerEngine() { return _powerEngine; }
    /** @brief Return const reference to the PowerEngine instance. */
    const PowerEngine& powerEngine() const { return _powerEngine; }

    /** @brief Return mutable reference to the stock RunawayDetector. */
    RunawayDetector& runawayDetector() { return _runawayDetector; }
    /** @brief Return const reference to the stock RunawayDetector. */
    const RunawayDetector& runawayDetector() const { return _runawayDetector; }

    // --- Telemetry Accessors ---
    /** @brief Return the current crank cadence in RPM. */
    float getCadenceRPM() const { return _cadenceSensor.getRPM(); }
    /** @brief Return the latest computed power output in watts. */
    float getPowerWatts() const { return _powerEngine.getLastPower(); }
    /** @brief Return the filtered 12-bit potentiometer wiper ADC reading. */
    uint16_t getFilteredWiper() const { return _resistanceSensor.getFilteredWiper(); }
    /** @brief Return the current normalized cam position p̃ in [0.0, 1.0]. */
    float getNormalizedPosition() const;
    /** @brief Return the current continuous Echelon resistance level in [1.0, 32.0]. */
    float getContinuousLevel() const;
    /** @brief Return the current integer Echelon resistance level in [1..32]. */
    uint8_t getEchelonLevel() const;
    /** @brief Return the current FTMS internal resistance level in [0..255]. */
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
