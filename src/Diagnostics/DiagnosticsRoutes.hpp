#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Diagnostics/DiagnosticsRoutes.hpp
 * Description: Diagnostics and run-data query REST API route registration plus native-testable event payload decoders.
 *
 * Standalone class that registers `/api/echenon/events`, `/api/echenon/runs`,
 * `/api/echenon/runs/<id>.csv.gz`, and `DELETE /api/echenon/runs/<id>` on a
 * PsychicHttpServer. Dependencies are injected by reference; this class does
 * not own DiagnosticsModule or RidePersistence.
 *
 * Route registration methods are guarded with `#ifndef UNIT_TEST` since they
 * depend on PsychicHttpServer (ESP32 only). Helper functions like
 * `diagEventTypeToString()` and payload decoding are unconditionally compiled
 * for native testing.
 *
 * Exported Functions/Classes:
 * - diagEventTypeToString():     Convert DiagEventType enum to uppercase string
 * - decodeBootPayload():         Decode 24-bit LE boot uptime payload (seconds)
 * - decodeSessionStartPayload(): Decode 16-bit LE session ID payload
 * - decodeSessionEndPayload():   Decode duration and approximate record count payload
 * - decodeRunawayPayload():      Decode runaway alert duration payload (ms)
 * - decodeCalibrationPayload():  Decode calibration type payload byte
 * - decodeFirmwarePayload():     Decode firmware major/minor/patch version payload
 * - formatPayloadJson():         Format event payload JSON fragment into caller buffer
 * - DiagnosticsRoutes:           Registers diagnostic event and persisted ride REST routes
 *   - DiagnosticsRoutes():       Bind non-owning DiagnosticsModule and RidePersistence refs
 *   - registerRoutes():          Register `/api/echenon/events` and `/api/echenon/runs` routes
 */

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "Diagnostics/DiagnosticsModule.hpp"

namespace echenon {

// Forward declarations
class RidePersistence;

// =============================================================================
// Event Type String Conversion (unconditional — native-testable)
// =============================================================================

/** @brief Returns canonical uppercase string for the given DiagEventType ("UNKNOWN" if unrecognized). */
const char* diagEventTypeToString(DiagEventType type);

// =============================================================================
// Payload Decoding Helpers (unconditional — native-testable)
// =============================================================================

/** @brief Decode BOOT payload: 3-byte little-endian uptime_s (max 16,777,215). */
inline uint32_t decodeBootPayload(const uint8_t payload[3]) {
    return static_cast<uint32_t>(payload[0])
         | (static_cast<uint32_t>(payload[1]) << 8)
         | (static_cast<uint32_t>(payload[2]) << 16);
}

/** @brief Decode SESSION_START payload: low 16-bit LE session_id (payload[2] unused). */
inline uint32_t decodeSessionStartPayload(const uint8_t payload[3]) {
    return static_cast<uint32_t>(payload[0])
         | (static_cast<uint32_t>(payload[1]) << 8);
}

/** @brief Decode SESSION_END payload: duration_s (uint16 LE) and approximate record count (payload[2] * 64). */
inline void decodeSessionEndPayload(const uint8_t payload[3],
                                    uint16_t& duration_s,
                                    uint16_t& record_count_approx) {
    duration_s = static_cast<uint16_t>(payload[0])
               | (static_cast<uint16_t>(payload[1]) << 8);
    record_count_approx = static_cast<uint16_t>(payload[2]) * 64u;
}

/** @brief Decode RUNAWAY_ALERT payload: 16-bit LE tenths-of-second duration returned in milliseconds. */
inline uint32_t decodeRunawayPayload(const uint8_t payload[3]) {
    uint32_t scaled = static_cast<uint32_t>(payload[0])
                    | (static_cast<uint32_t>(payload[1]) << 8);
    return scaled * 100u;
}

/** @brief Decode CALIBRATION_DONE payload: calibration_type in payload[0] (0=initial, 1=recalibration). */
inline uint8_t decodeCalibrationPayload(const uint8_t payload[3]) {
    return payload[0];
}

/** @brief Decode FIRMWARE_CHANGE payload: major.minor.patch version bytes. */
inline void decodeFirmwarePayload(const uint8_t payload[3],
                                  uint8_t& major,
                                  uint8_t& minor,
                                  uint8_t& patch) {
    major = payload[0];
    minor = payload[1];
    patch = payload[2];
}

/** @brief Format the type-specific payload JSON fragment into buf; return bytes written or 0 on error. */
int formatPayloadJson(DiagEventType type, const uint8_t payload[3],
                      char* buf, size_t buf_size);

} // namespace echenon

// =============================================================================
// Forward declarations in global namespace (PsychicHttp, AuthManager)
// =============================================================================

#ifndef UNIT_TEST
class PsychicHttpServer;
class AuthManager;
#endif

// =============================================================================
// DiagnosticsRoutes Class
// =============================================================================

namespace echenon {

/**
 * @brief Registers HTTP routes for diagnostic event queries and persisted ride CSV downloads.
 */
class DiagnosticsRoutes {
public:
    /** @brief Construct DiagnosticsRoutes with non-owning references to diagnostics and persistence modules. */
    DiagnosticsRoutes(DiagnosticsModule& diag, RidePersistence& persistence);

    /** @brief Register all diagnostic routes on the given server using auth for authentication checks. */
#ifndef UNIT_TEST
    void registerRoutes(PsychicHttpServer& server, AuthManager& auth);
#endif

private:
    DiagnosticsModule& _diag;
    RidePersistence&   _persistence;
};

} // namespace echenon
