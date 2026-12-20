#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: lib/BleCodecs/HREvents.hpp
 * Description: EventBus heart-rate topic, sample payload, and contact-state definitions (SPEC §8.2, §8.4).
 *
 * Exported Functions/Classes:
 * - HRContactState: Heart-rate strap contact/connection state enum
 * - HrSample:       EventBus payload struct for topic "echenon.hr"
 * - HR_TOPIC:       Canonical EventBus topic name ("echenon.hr")
 */

#include <cstdint>

namespace echenon {

/** @brief HR contact state machine (SPEC §8.2, §8.4). */
enum class HRContactState : uint8_t {
    UNKNOWN = 0,     ///< No data yet
    ACTIVE,          ///< Valid HR reading
    NO_CONTACT,      ///< BPM = 0 or contact flags say off-skin
    DISCONNECTED     ///< BLE connection lost
};

/** @brief EventBus payload for topic "echenon.hr". */
struct HrSample {
    uint8_t        bpm;            ///< 0 = no contact / stale
    HRContactState contactState;   ///< Current strap contact/connection state
    uint32_t       receivedAtMs;   ///< millis() when received
};

inline constexpr const char* HR_TOPIC = "echenon.hr"; // EventBus topic name for heart-rate samples

} // namespace echenon
