/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Sensors/BikeSensorModule.cpp
 * Description: Implementation of BikeSensorModule lifecycle, tick loop, runaway alerts, and telemetry fan-out.
 *
 * Exported Classes:
 * - BikeSensorModule: Implements sensor initialization, level conversion, runaway checks, and peer fan-out
 *
 *   Lifecycle:
 *   - begin(): Initialize cadence/resistance sensors and load default power model
 *
 *   Own Public API:
 *   - getNormalizedPosition() / getContinuousLevel() / getEchelonLevel() / getInternalLevel()
 *
 *   ITickable:
 *   - tick(): Advance sensors, compute power, check runaway, and push telemetry to peers
 */

#include "Sensors/BikeSensorModule.hpp"
#include "Calibration/CalibrationWizard.hpp"
#include "Diagnostics/DiagnosticsModule.hpp"

#include <cmath>

#ifndef UNIT_TEST
#include <Arduino.h>
#include <esp_log.h>
#ifdef BOARD_HEADER
#include <cstddef>
#include BOARD_HEADER
#endif
#include "Telemetry/LiveFeed.hpp"
#endif

#ifdef WITH_FTMS
#include "Ble/FTMSServer.hpp"
#endif

#ifdef WITH_SESSION
#include "Session/SessionManager.hpp"
#endif

#ifdef WITH_BLE
#include "Ble/HRMClient.hpp"
#endif

#ifdef WITH_CALIBRATION_RIG
#include "Diagnostics/CalibrationRig.hpp"
#endif

#ifndef UNIT_TEST
static constexpr const char* TAG = "BikeSensorModule";
#endif

namespace echenon {

void BikeSensorModule::begin() {
    _cadenceSensor.begin();
    _resistanceSensor.begin();
    _powerEngine.loadDefault();
}

float BikeSensorModule::getNormalizedPosition() const {
    const float wiper = _resistanceSensor.getFilteredWiperFloat();
    return _calibrationWizard
        ? _calibrationWizard->wiperToNormalized(wiper)
        : LevelMapping::wiperToNormalized(wiper);
}

float BikeSensorModule::getContinuousLevel() const {
    const float wiper = _resistanceSensor.getFilteredWiperFloat();
    return _calibrationWizard
        ? _calibrationWizard->wiperToLevel(wiper)
        : LevelMapping::wiperToLevel(wiper);
}

uint8_t BikeSensorModule::getEchelonLevel() const {
    const float wiper = _resistanceSensor.getFilteredWiperFloat();
    if (_calibrationWizard) {
        return LevelMapping::wiperToEchelon(
            wiper, _calibrationWizard->getPotMin(), _calibrationWizard->getPotMax());
    }
    return LevelMapping::wiperToEchelon(wiper);
}

uint8_t BikeSensorModule::getInternalLevel() const {
    const float wiper = _resistanceSensor.getFilteredWiperFloat();
    if (_calibrationWizard) {
        return LevelMapping::wiperToInternal(
            wiper, _calibrationWizard->getPotMin(), _calibrationWizard->getPotMax());
    }
    return LevelMapping::wiperToInternal(wiper);
}

void BikeSensorModule::tick(uint32_t currentMillis) {
    _cadenceSensor.tick(currentMillis);
    _resistanceSensor.tick(currentMillis);

    const float wiperFloat = _resistanceSensor.getFilteredWiperFloat();
    const bool posDone = (_calibrationWizard != nullptr) && _calibrationWizard->isPosDone();
    const float pTilde = _calibrationWizard
        ? _calibrationWizard->wiperToNormalized(wiperFloat)
        : LevelMapping::wiperToNormalized(wiperFloat);
    const float cadenceRpm = _cadenceSensor.getRPM();
    _powerEngine.tickFromNormalized(pTilde, cadenceRpm);

    // Runaway detection
    if (_runawayDetector.tick(currentMillis, _resistanceSensor.getFilteredWiper())) {
#ifndef UNIT_TEST
        ESP_LOGW(TAG, "Runaway detected: wiper %u outside [%u, %u] for %u s",
                 _resistanceSensor.getFilteredWiper(),
                 RunawayDetector::RANGE_MIN,
                 RunawayDetector::RANGE_MAX,
                 _runawayDetector.getTimeoutSeconds());
#endif
        if (_diagnostics) {
            _diagnostics->recordRunawayAlert(
                _diagnostics->getCurrentEpoch(),
                _runawayDetector.getRunawayDurationMs());
        }
    }

    // Compute Peloton resistance and virtual speed
    const uint8_t pelotonRes = posDone
        ? PowerEngine::computePelotonResistanceFromNormalized(
              pTilde, _powerEngine.getPhysicsParams())
        : 0;
    const float speedKph = PowerEngine::computeVirtualSpeedKph(_powerEngine.getLastPower());

#ifdef WITH_FTMS
    if (_ftmsServer) {
        const uint8_t ftmsInternalRes = posDone
            ? LevelMapping::normalizedToInternal(pTilde)
            : LevelMapping::INTERNAL_RESISTANCE_UNCALIBRATED;
        const int16_t ftmsPowerWatts = static_cast<int16_t>(std::round(_powerEngine.getLastPower()));
        _ftmsServer->updateTelemetry(speedKph, cadenceRpm,
                                      ftmsInternalRes,
                                      ftmsPowerWatts);
    }
#endif

#ifdef WITH_SESSION
    const char* sessionStateStr = "IDLE";
    uint32_t sessionElapsedS = 0;
    if (_sessionManager != nullptr) {
        if (_sessionManager->getState() == SessionState::ENDED && cadenceRpm > 0.0f) {
            _sessionManager->resetToIdle(currentMillis);
        }
        const uint8_t sessInternalRes = posDone
            ? LevelMapping::normalizedToInternal(pTilde)
            : LevelMapping::INTERNAL_RESISTANCE_UNCALIBRATED;
        _sessionManager->updateTelemetry(
            _powerEngine.getLastPower(),
            cadenceRpm,
            sessInternalRes,
            posDone);
        sessionStateStr = sessionStateToString(_sessionManager->getState());
        sessionElapsedS = _sessionManager->getElapsedSec();
    }
#endif

#ifndef UNIT_TEST
    if (_liveFeed) {
        uint8_t liveHrBpm = 0;
#ifdef WITH_BLE
        if (_hrmClient) {
            liveHrBpm = _hrmClient->getHeartRateBpm();
        }
#endif
#ifdef WITH_SESSION
        if (liveHrBpm == 0 && _sessionManager != nullptr) {
            liveHrBpm = _sessionManager->getHeartRateBpm();
        }
#endif

        const uint16_t livePotRaw = _resistanceSensor.getRawWiper();
        const uint32_t liveCadIntervalUs = _cadenceSensor.getLastPulseInterval();
        const bool liveCadPin = digitalRead(PIN_CADENCE);
        const uint16_t liveEncVcc = analogRead(PIN_KNOB_ENC_VCC);
        const uint16_t liveMotP = analogRead(PIN_MOTOR_SENSE_P);
        const uint16_t liveMotN = analogRead(PIN_MOTOR_SENSE_N);

        bool liveBleConn = false;
#ifdef WITH_BLE
        if (_hrmClient) {
            liveBleConn = (_hrmClient->getContactState() == HRContactState::ACTIVE);
        }
#endif

#ifdef WITH_SESSION
        _liveFeed->tick(currentMillis,
                        cadenceRpm,
                        getEchelonLevel(),
                        getInternalLevel(),
                        _powerEngine.getLastPower(),
                        _resistanceSensor.getFilteredWiper(),
                        0,
                        0,
                        _runawayDetector.isRunaway(),
                        pelotonRes,
                        speedKph,
                        sessionStateStr,
                        sessionElapsedS,
                        liveHrBpm,
                        livePotRaw,
                        wiperFloat,
                        pTilde,
                        liveCadIntervalUs,
                        liveCadPin,
                        liveEncVcc,
                        liveMotP,
                        liveMotN,
                        liveBleConn,
                        posDone);
#else
        _liveFeed->tick(currentMillis,
                        cadenceRpm,
                        getEchelonLevel(),
                        getInternalLevel(),
                        _powerEngine.getLastPower(),
                        _resistanceSensor.getFilteredWiper(),
                        0,
                        0,
                        _runawayDetector.isRunaway(),
                        pelotonRes,
                        speedKph,
                        "IDLE",
                        0,
                        liveHrBpm,
                        livePotRaw,
                        wiperFloat,
                        pTilde,
                        liveCadIntervalUs,
                        liveCadPin,
                        liveEncVcc,
                        liveMotP,
                        liveMotN,
                        liveBleConn,
                        false);
#endif
    }
#endif // !UNIT_TEST

#ifdef WITH_CALIBRATION_RIG
    if (_calibrationRig) {
        _calibrationRig->tick(currentMillis, _resistanceSensor.getFilteredWiper());
    }
#endif
}

} // namespace echenon
