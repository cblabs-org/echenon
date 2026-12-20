#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: lib/PowerModel/LevelMapping.hpp
 * Description: Resistance potentiometer wiper, Echelon 1-32 level, FTMS internal 0-255, and Peloton scale conversions.
 * Reference: Resistance scale mapping concepts reference MIT-licensed prior art
 *            (ptx2/gymnasticon, cagnulein/qdomyos-zwift, lefty01/ESP32_TTGO_FTMS; see SPEC.md §2.3).
 *
 * Exported Functions/Classes:
 * - LevelMapping::WORKING_RANGE_MIN:                Default potentiometer ADC count at level 1 (171)
 * - LevelMapping::WORKING_RANGE_MAX:                Default potentiometer ADC count at level 32 (1333)
 * - LevelMapping::B03_SLOPE:                        Linear ADC counts per Echelon level
 * - LevelMapping::B03_INTERCEPT:                    Linear ADC intercept at level 0
 * - LevelMapping::INTERNAL_RESISTANCE_UNCALIBRATED: Sentinel for uncalibrated resistance (255)
 * - LevelMapping::wiperToNormalized():              Map wiper ADC count to normalized [0.0, 1.0]
 * - LevelMapping::wiperToLevel():                   Map wiper ADC count to continuous Echelon level [1.0, 32.0]
 * - LevelMapping::levelToInternal():                Map continuous level to canonical internal scale [0..255]
 * - LevelMapping::internalToEchelon():              Map internal scale to discrete Echelon level [1..32]
 * - LevelMapping::echelonToInternal():              Map discrete Echelon level to internal scale [0..255]
 * - LevelMapping::wiperToEchelon():                 Map wiper ADC count to discrete Echelon level [1..32]
 * - LevelMapping::wiperToInternal():                Map wiper ADC count to internal scale [0..255]
 * - LevelMapping::echelonContinuousToNormalized():  Map continuous level to normalized [0.0, 1.0]
 * - LevelMapping::normalizedToEchelonContinuous():  Map normalized [0.0, 1.0] to continuous level [1.0, 32.0]
 * - LevelMapping::normalizedToInternal():           Map normalized [0.0, 1.0] to internal scale [0..254]
 * - LevelMapping::internalToNormalized():           Map internal scale [0..254] to normalized [0.0, 1.0]
 * - LevelMapping::internalToPeloton():              Map internal scale to Peloton 0-100 power-equivalence
 */

#include <cstdint>
#include <cmath>
#include <algorithm>

namespace echenon {
namespace LevelMapping {

    // Constants — C07 320-point sweep model (docs/power-physics-model.md §1)
    constexpr uint16_t WORKING_RANGE_MIN = 171;   ///< Default potentiometer ADC count at Echelon level 1
    constexpr uint16_t WORKING_RANGE_MAX = 1333;  ///< Default potentiometer ADC count at Echelon level 32
    constexpr float B03_SLOPE = (1333.0f - 171.0f) / 31.0f; ///< B03 linear ADC counts per Echelon level (37.483871f)
    constexpr float B03_INTERCEPT = 171.0f - B03_SLOPE;     ///< B03 linear intercept at level 0 (133.516129f)

    /** @brief Convert wiper (float) to normalized cam position p̃ ∈ [0.0, 1.0]. */
    inline float wiperToNormalized(
        float wiper,
        float potMin = static_cast<float>(WORKING_RANGE_MIN),
        float potMax = static_cast<float>(WORKING_RANGE_MAX)) {
        if (!std::isfinite(wiper) || !std::isfinite(potMin) ||
            !std::isfinite(potMax) || potMax <= potMin) {
            return 0.0f;
        }
        return std::clamp((wiper - potMin) / (potMax - potMin), 0.0f, 1.0f);
    }

    /** @brief Convert wiper ADC count to continuous Echelon level (float, clamped 1.0–32.0). */
    float wiperToLevel(
        float wiper,
        float potMin = static_cast<float>(WORKING_RANGE_MIN),
        float potMax = static_cast<float>(WORKING_RANGE_MAX));

    /** @brief Convert continuous level to canonical internal scale i ∈ 0…255: round((level - 1) × 255 / 31). */
    uint8_t levelToInternal(float level);

    /** @brief Convert internal scale to Echelon display level L ∈ 1…32: round(i × 31 / 255) + 1. */
    uint8_t internalToEchelon(uint8_t i);

    /** @brief Convert Echelon level to internal scale: round((L - 1) × 255 / 31). */
    uint8_t echelonToInternal(uint8_t echelonLevel);

    /** @brief Convenience helper mapping wiper ADC count to discrete Echelon level (1..32). */
    uint8_t wiperToEchelon(
        float wiper,
        float potMin = static_cast<float>(WORKING_RANGE_MIN),
        float potMax = static_cast<float>(WORKING_RANGE_MAX));

    /** @brief Convenience helper mapping wiper ADC count to FTMS internal scale (0..255). */
    uint8_t wiperToInternal(
        float wiper,
        float potMin = static_cast<float>(WORKING_RANGE_MIN),
        float potMax = static_cast<float>(WORKING_RANGE_MAX));

    // =========================================================================
    // WO-05.1: Unified BikeMetrics — Normalized cam/wiper position helpers
    // =========================================================================

    constexpr uint8_t INTERNAL_RESISTANCE_UNCALIBRATED = 255; // FTMS internal resistance sentinel: device not yet calibrated

    /**
     * @brief Convert Echelon continuous level to normalized cam position p̃ ∈ [0.0, 1.0].
     * @return Normalized position, or 0.0f for non-finite inputs.
     */
    inline float echelonContinuousToNormalized(float continuous_level) {
        if (!std::isfinite(continuous_level)) return 0.0f;
        return std::clamp((continuous_level - 1.0f) / 31.0f, 0.0f, 1.0f);
    }

    /** @brief Convert normalized cam position to Echelon continuous level ℓ ∈ [1.0, 32.0]. */
    inline float normalizedToEchelonContinuous(float p_tilde) {
        return 1.0f + 31.0f * std::clamp(p_tilde, 0.0f, 1.0f);
    }

    /** @brief Convert normalized cam position to FTMS internal scale i ∈ {0..254} (255 = UNCALIBRATED). */
    inline uint8_t normalizedToInternal(float p_tilde) {
        return static_cast<uint8_t>(
            std::round(254.0f * std::clamp(p_tilde, 0.0f, 1.0f)));
    }

    /**
     * @brief Convert FTMS internal scale to normalized cam position.
     * @return Normalized position, or 0.0f if internal == INTERNAL_RESISTANCE_UNCALIBRATED (255).
     */
    inline float internalToNormalized(uint8_t internal) {
        if (internal == INTERNAL_RESISTANCE_UNCALIBRATED) return 0.0f;
        return std::clamp(static_cast<float>(internal) / 254.0f, 0.0f, 1.0f);
    }

    /**
     * @brief Convert Echelon internal scale (0..255) to Peloton 0–100 power-equivalence level.
     *
     * Uses the Peloton power-equivalence formula at 80 RPM reference cadence.
     * @return Peloton resistance (0..100), or 0 if internal == 255 (UNCALIBRATED sentinel).
     */
    uint8_t internalToPeloton(uint8_t internal);

} // namespace LevelMapping
} // namespace echenon
