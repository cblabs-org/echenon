#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: lib/SignalMath/RunawayDetector.hpp
 * Description: Edge-triggered detector for out-of-range stock resistance potentiometer runaway conditions.
 *
 * Exported Functions/Classes:
 * - RunawayDetector: Edge-triggered out-of-range potentiometer runaway detector
 *   - setTimeoutSeconds():     Configure out-of-range timeout threshold (seconds)
 *   - getTimeoutSeconds():     Return configured timeout threshold (seconds)
 *   - tick():                  Advance detector with current timestamp and filtered wiper
 *   - isRunaway():             Return true while currently in runaway state
 *   - wasTriggered():          Return latched flag set once runaway occurred
 *   - getRunawayDurationMs():  Return elapsed out-of-range duration (ms)
 *   - reset():                 Clear runaway state and latched trigger flag
 */

#include <cstdint>

namespace echenon {

/**
 * @brief Detects stock-runaway conditions when the display-path wiper stays
 *        outside the working range for longer than a configurable timeout.
 *
 * Behaviour:
 * - When the filtered wiper is outside [RANGE_MIN, RANGE_MAX]:
 *   - If not already tracking: record the start time, begin tracking
 *   - If already tracking and timeout exceeded: trigger runaway
 * - When the wiper returns to range: clear the timer and runaway state
 *   (_wasTriggered remains latched until explicit reset())
 * - tick() returns true only on the first detection tick (edge detection)
 */
class RunawayDetector {
public:
    static constexpr uint16_t DEFAULT_TIMEOUT_S = 10; ///< Default out-of-range timeout in seconds (owner decision 2026-10-20)

    // Working range constants (from LevelMapping §5.2)
    static constexpr uint16_t RANGE_MIN = 165;  ///< Lower working-range ADC bound
    static constexpr uint16_t RANGE_MAX = 1327; ///< Upper working-range ADC bound

    /** @brief Default constructor. */
    RunawayDetector() = default;

    // --- Configuration ---
    /** @brief Set the out-of-range duration threshold in seconds before flagging runaway. */
    void setTimeoutSeconds(uint16_t seconds);
    /** @brief Return the configured out-of-range timeout in seconds. */
    uint16_t getTimeoutSeconds() const;

    // --- Tick ---
    /**
     * @brief Advance runaway tracking with the current filtered wiper count and millis.
     * @return true only on the first detection tick (transition edge).
     */
    bool tick(uint32_t currentMillis, uint16_t filteredWiper);

    // --- State Queries ---
    /** @brief Return true if currently in runaway state. */
    bool isRunaway() const;
    /** @brief Return latched flag indicating runaway triggered since last reset(). */
    bool wasTriggered() const;
    /** @brief Return how long the wiper has been out of range in ms (0 if in range). */
    uint32_t getRunawayDurationMs() const;

    // --- Reset ---
    /** @brief Clear all state including the latched wasTriggered flag. */
    void reset();

private:
    uint16_t _timeoutS = DEFAULT_TIMEOUT_S;
    uint32_t _outOfRangeStartMs = 0;
    uint32_t _lastTickMs = 0;
    bool _outOfRange = false;
    bool _runawayDetected = false;
    bool _wasTriggered = false;
};

} // namespace echenon
