#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Calibration/CalibrationWizard.hpp
 * Description: 32-level passive resistance potentiometer calibration wizard and linear endpoint fitter.
 *
 * Exported Functions/Classes:
 * - CalibrationWizard: 32-level passive position calibration state machine and OLS fitter
 *   - State:                  Wizard lifecycle enum (IDLE, STARTED, RECORDING, COMPLETED)
 *   - setResistanceSensor():  Attach or replace ResistanceSensor pointer
 *   - start() / stop():       Start or cancel calibration sequence
 *   - recordLevel():          Record filtered wiper count for level 1..32
 *   - isActive():             Return true during STARTED or RECORDING
 *   - getCurrentStep():       Return next expected 1-indexed level step
 *   - isComplete():           Return true once all 32 levels are recorded
 *   - getState():             Return current wizard State
 *   - getTable():             Return pointer to 32-entry wiper calibration table
 *   - getTableEntry():        Return recorded wiper count for level 1..32
 *   - setTableEntry():        Set wiper count for level 1..32 and refit endpoints
 *   - isPosDone():            Return true if table is populated and differs from stock default
 *   - fitLinearEndpoints():   Fit OLS potMin/potMax endpoints across recorded entries
 *   - getPotMin()/getPotMax(): Return fitted minimum and maximum pot counts
 *   - wiperToNormalized():    Map wiper count to normalized cam position [0.0, 1.0]
 *   - wiperToLevel():         Map wiper count to continuous Echelon level [1.0, 32.0]
 *   - wiperToEchelon():       Map wiper count to integer Echelon level [1..32]
 *   - reset():                Clear table, reset state to IDLE, and restore defaults
 */

#include <cstdint>
#include <cstddef>
#include "PowerModel/LevelMapping.hpp"

namespace echenon {

class ResistanceSensor;

/**
 * @brief State machine for passive position calibration (SPEC §6.3).
 *
 * Steps through levels 1–32 while recording the filtered wiper counts
 * from ResistanceSensor at each level.
 */
class CalibrationWizard {
public:
    static constexpr uint8_t TOTAL_LEVELS = 32; ///< Number of discrete Echelon resistance levels (1-32)

    /** @brief Calibration wizard lifecycle states. */
    enum class State : uint8_t {
        IDLE = 0,      ///< Calibration inactive
        STARTED = 1,   ///< Calibration started, awaiting level 1
        RECORDING = 2, ///< Recording levels 1-32 sequentially
        COMPLETED = 3  ///< All 32 levels recorded
    };

    /** @brief Construct a CalibrationWizard optionally bound to a ResistanceSensor. */
    explicit CalibrationWizard(ResistanceSensor* sensor = nullptr);
    /** @brief Default destructor. */
    ~CalibrationWizard() = default;

    /** @brief Attach or replace the ResistanceSensor used by single-arg recordLevel(). */
    void setResistanceSensor(ResistanceSensor* sensor) { _sensor = sensor; }

    /** @brief Start calibration, moving state to STARTED (awaiting level 1). */
    void start();

    /** @brief Stop or cancel calibration, moving state to IDLE. */
    void stop();

    /** @brief Record the current filtered wiper count at consoleLevel (1–32) using attached sensor. */
    bool recordLevel(uint8_t consoleLevel);

    /** @brief Record wiper count directly at consoleLevel (1-32) for testing or direct injection. */
    bool recordLevel(uint8_t consoleLevel, uint16_t wiperCount);

    /** @brief Return true while calibration is in STARTED or RECORDING state. */
    bool isActive() const { return _state == State::STARTED || _state == State::RECORDING; }
    /** @brief Return the 1-indexed next expected level step (0 when idle). */
    uint8_t getCurrentStep() const { return _currentStep; }
    /** @brief Return true once all 32 levels have been recorded. */
    bool isComplete() const { return _isComplete; }
    /** @brief Return the current wizard state. */
    State getState() const { return _state; }

    /** @brief Return pointer to the 32-entry wiper calibration table. */
    const uint16_t* getTable() const { return _table; }
    /** @brief Return the recorded wiper count for 1-indexed level (1..32), or 0 if out of range. */
    uint16_t getTableEntry(uint8_t level) const;
    /** @brief Set the wiper count for 1-indexed level (1..32) and update fitted endpoints. */
    void setTableEntry(uint8_t level, uint16_t wiper);

    /** @brief Return true if all 32 entries are populated and differ from the stock default curve. */
    bool isPosDone() const;

    /** @brief Fit ordinary least-squares pot endpoints (potMin, potMax) across recorded entries. */
    bool fitLinearEndpoints(float& outPotMin, float& outPotMax) const;
    /** @brief Return the fitted minimum potentiometer count (level 1). */
    float getPotMin() const { return _potMin; }
    /** @brief Return the fitted maximum potentiometer count (level 32). */
    float getPotMax() const { return _potMax; }

    /** @brief Map a wiper reading to normalized cam position [0.0, 1.0] using fitted endpoints. */
    float wiperToNormalized(float wiper) const {
        return LevelMapping::wiperToNormalized(wiper, _potMin, _potMax);
    }
    /** @brief Map a wiper reading to continuous Echelon level [1.0, 32.0] using fitted endpoints. */
    float wiperToLevel(float wiper) const {
        return LevelMapping::wiperToLevel(wiper, _potMin, _potMax);
    }
    /** @brief Map a wiper reading to integer Echelon level [1..32] using fitted endpoints. */
    uint8_t wiperToEchelon(float wiper) const {
        return LevelMapping::wiperToEchelon(wiper, _potMin, _potMax);
    }

    /** @brief Clear calibration table, reset state to IDLE, and restore default pot endpoints. */
    void reset();

private:
    void updateFittedEndpoints();

    ResistanceSensor* _sensor = nullptr;
    State _state = State::IDLE;
    uint8_t _currentStep = 0;
    bool _isComplete = false;
    uint16_t _table[TOTAL_LEVELS] = {};
    float _potMin = static_cast<float>(LevelMapping::WORKING_RANGE_MIN);
    float _potMax = static_cast<float>(LevelMapping::WORKING_RANGE_MAX);
};

} // namespace echenon
