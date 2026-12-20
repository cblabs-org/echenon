#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Diagnostics/QuadratureGenerator.hpp
 * Description: Two-channel Gray-code quadrature encoder waveform generator for the calibration rig.
 *
 * Exported Functions/Classes:
 * - QuadratureGenerator: Generates 2-bit Gray-code quadrature waveforms on two GPIO pins
 *   - Direction:         Stepping direction enum (UP, DOWN)
 *   - begin():           Configure assigned GPIO pins as OUTPUT and drive initial state
 *   - setPins():         Update GPIO pin numbers without driving outputs
 *   - step():            Advance one quadrature edge in the specified direction
 *   - getState():        Return current 2-bit Gray-code state (0-3)
 *   - getTotalSteps():   Return signed net step count since begin() or reset()
 *   - reset():           Reset quadrature state and step count to 0
 *   - getPinLevels():    Compute expected (pinA, pinB) logic levels for state 0-3
 */

#include <cstdint>
#include <cstddef>

namespace echenon {

/**
 * @brief Generates 2-bit Gray-code quadrature waveforms on two GPIO pins
 *        to simulate console resistance knob rotation for the calibration rig.
 */
class QuadratureGenerator {
public:
    /** @brief Quadrature stepping direction. */
    enum class Direction {
        UP,   ///< Increment resistance level (clockwise)
        DOWN  ///< Decrement resistance level (counter-clockwise)
    };

    /** @brief Construct generator bound to two GPIO pins (-1 means unconfigured / test mode). */
    explicit QuadratureGenerator(int8_t pinA = -1, int8_t pinB = -1);

    /** @brief Configure assigned GPIOs as OUTPUT and drive initial quadrature state. */
    void begin();
    /** @brief Assign GPIO pins, configure as OUTPUT, and drive initial quadrature state. */
    void begin(int8_t pinA, int8_t pinB);
    /** @brief Update the GPIO pin numbers without driving outputs. */
    void setPins(int8_t pinA, int8_t pinB) { _pinA = pinA; _pinB = pinB; }

    /** @brief Advance one quadrature state (one edge); call at ~50 ms intervals for ~200 ms per detent. */
    void step(Direction dir);

    /** @brief Return the current 2-bit Gray-code quadrature state (0-3). */
    uint8_t getState() const { return _state; }

    /** @brief Return the signed net step count since begin() or reset(). */
    int32_t getTotalSteps() const { return _totalSteps; }

    /** @brief Reset quadrature state and step count to 0 and apply outputs. */
    void reset();

    /** @brief Compute the expected (pinA, pinB) logic levels for a given 0-3 quadrature state. */
    static void getPinLevels(uint8_t state, bool& pinA, bool& pinB);

private:
    void applyState();  // Write current state to GPIOs

    int8_t _pinA = -1;
    int8_t _pinB = -1;
    uint8_t _state = 0;       // 0-3 Gray code state
    int32_t _totalSteps = 0;
};

} // namespace echenon
