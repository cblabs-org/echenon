#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Telemetry/LiveFeed.hpp
 * Description: Rate-limited WebSocket telemetry broadcaster and IWebContributor for /ws/echenon/live and dashboard asset.
 *
 * Exported Classes:
 * - LiveFeed: Rate-limited WebSocket broadcaster and HTTP live telemetry contributor
 *
 *   Lifecycle:
 *   - LiveFeed() / ~LiveFeed():      Default lifecycle
 *
 *   Own Public API:
 *   - formatLiveFeedJson():          Format 14-field /ws/echenon/live JSON telemetry frame
 *   - setIntervalMs() / getIntervalMs(): Configure or query minimum broadcast interval (ms)
 *   - setHandler() / setWebServerManager(): Bind WS handler and client LRU manager
 *   - setAuthManager() / setBikeSensorModule() / setDiagnosticsModule(): Core peer injection
 *   - setSessionManager() / setHRMClient() / setSignalLogger(): Optional peer injection
 *   - seedBroadcastTime():           Seed last-broadcast timestamp for phase interleaving
 *   - tick():                        Broadcast core, extended, or full telemetry JSON frames
 *
 *   IWebContributor:
 *   - registerRoutes():              Register /ws/echenon/live, /echenon-dashboard.js, and /api/echenon/live
 *   - registerTabs():                No-op tab registration hook
 */

#include <cstddef>
#include <cstdint>
#include <string>

#include "AppFoundation.h"

class PsychicHttpServer;
class ITabRegistry;
class PsychicWebSocketHandler;
class WebServerManager;
class AuthManager;

namespace echenon {

class BikeSensorModule;
class DiagnosticsModule;

#ifdef WITH_SESSION
class SessionManager;
#endif

#ifdef WITH_BLE
class HRMClient;
#endif

#ifdef WITH_SIGNAL_LOGGER
class SignalLogger;
#endif

/**
 * @brief Rate-limited WebSocket broadcaster pushing live bike telemetry
 *        and optional diagnostic sensor fields to connected portal clients.
 *
 * Implements IWebContributor for `/ws/echenon/live` and `/echenon-dashboard.js`.
 */
class LiveFeed : public IWebContributor {
public:
    /** @brief Default constructor. */
    LiveFeed() = default;
    /** @brief Default destructor. */
    ~LiveFeed() override = default;

    // --- IWebContributor ---
    /** @brief Register `/ws/echenon/live` WebSocket endpoint and `/echenon-dashboard.js` portal asset. */
    void registerRoutes(PsychicHttpServer& server) override;
    /** @brief No-op tab registration (dashboard tab is registered separately). */
    void registerTabs(ITabRegistry& registry) override;

    /**
     * @brief Format the 14-field /ws/echenon/live JSON telemetry frame including
     *        session_state, session_elapsed_s, and instantaneous heart rate (hr).
     */
    static std::string formatLiveFeedJson(float cadenceRpm,
                                          uint8_t levelEchelon,
                                          uint8_t levelInternal,
                                          float powerWatts,
                                          uint16_t potAdc,
                                          int8_t motorDir,
                                          int32_t encoderDelta,
                                          bool runaway,
                                          uint8_t pelotonResistance,
                                          float speedKph,
                                          const char* sessionState,
                                          uint32_t sessionElapsedS,
                                          uint32_t currentMillis,
                                          uint8_t hrBpm = 0);

    /** @brief Set the minimum broadcast interval in milliseconds (default 500 ms, ~2 Hz). */
    void setIntervalMs(uint32_t ms);
    /** @brief Return the configured broadcast interval in milliseconds. */
    uint32_t getIntervalMs() const;

#ifndef UNIT_TEST
    /** @brief Set the PsychicWebSocketHandler (called during route registration). */
    void setHandler(PsychicWebSocketHandler* handler);

    /** @brief Set the WebServerManager used to refresh client LRU recency on active WS push. */
    void setWebServerManager(WebServerManager* webServer);

    /** @brief Inject the AuthManager for portal auth checks on GET /api/echenon/live. */
    void setAuthManager(AuthManager* authManager) { _authManager = authManager; }
    /** @brief Inject the BikeSensorModule providing live cadence, power, resistance, and runaway status. */
    void setBikeSensorModule(BikeSensorModule* bikeSensors) { _bikeSensors = bikeSensors; }
    /** @brief Inject the optional DiagnosticsModule pointer. */
    void setDiagnosticsModule(DiagnosticsModule* diagnostics) { _diagnostics = diagnostics; }

#ifdef WITH_SESSION
    /** @brief Inject the optional SessionManager for session state and HR fallback. */
    void setSessionManager(SessionManager* sessionManager) { _sessionManager = sessionManager; }
#endif

#ifdef WITH_BLE
    /** @brief Inject the optional HRMClient for live heart-rate BPM. */
    void setHRMClient(HRMClient* hrmClient) { _hrmClient = hrmClient; }
#endif

#ifdef WITH_SIGNAL_LOGGER
    /** @brief Inject the optional SignalLogger for decimated ADC channel snapshots. */
    void setSignalLogger(SignalLogger* signalLogger) { _signalLogger = signalLogger; }
#endif

    /** @brief Seed the last-broadcast timestamp for phase-offset interleaving. */
    void seedBroadcastTime(uint32_t ms) { _lastBroadcast = ms; }

    /** @brief Broadcast core telemetry JSON to connected WS clients at the configured interval. */
    void tick(uint32_t currentMillis,
              float cadenceRPM,
              uint8_t echelonLevel,
              uint8_t internalLevel,
              float powerWatts,
              uint16_t potAdc,
              int8_t motorDir = 0,           // -1, 0, +1 from motor sense (0 for v1)
              int32_t encoderDelta = 0,       // from EncoderModule events (0 if not tracked)
              bool runaway = false,           // runaway detection state
              uint8_t pelotonResistance = 0,  // Peloton 0–100 power-equivalence
              float speedKph = 0.0f           // virtual flat-road speed (km/h)
              );

    /** @brief Broadcast extended telemetry including session state, elapsed seconds, and heart rate. */
    void tick(uint32_t currentMillis,
              float cadenceRPM,
              uint8_t echelonLevel,
              uint8_t internalLevel,
              float powerWatts,
              uint16_t potAdc,
              int8_t motorDir,
              int32_t encoderDelta,
              bool runaway,
              uint8_t pelotonResistance,
              float speedKph,
              const char* sessionState,
              uint32_t sessionElapsedS,
              uint8_t hrBpm = 0);

    /** @brief Broadcast extended telemetry using cadence-first argument ordering. */
    void tick(float cadenceRpm,
              uint8_t levelEchelon,
              uint8_t levelInternal,
              float powerWatts,
              uint16_t potAdc,
              int8_t motorDir,
              int32_t encoderDelta,
              bool runaway,
              uint8_t pelotonResistance,
              float speedKph,
              const char* sessionState,
              uint32_t sessionElapsedS,
              uint32_t currentMillis,
              uint8_t hrBpm = 0);

    /** @brief Broadcast full telemetry including raw/filtered ADC, cadence timing, and BLE status. */
    void tick(uint32_t currentMillis,
              float cadenceRPM,
              uint8_t echelonLevel,
              uint8_t internalLevel,
              float powerWatts,
              uint16_t potAdc,
              int8_t motorDir,
              int32_t encoderDelta,
              bool runaway,
              uint8_t pelotonResistance,
              float speedKph,
              const char* sessionState,
              uint32_t sessionElapsedS,
              uint8_t hrBpm,
              uint16_t potRaw,
              float potFiltered,
              float pTilde,
              uint32_t cadenceIntervalUs,
              bool cadencePin,
              uint16_t encVcc,
              uint16_t motorSenseP,
              uint16_t motorSenseN,
              bool bleConnected,
              bool calibrated);
#endif // UNIT_TEST

private:
#ifndef UNIT_TEST
    /** @brief Refresh httpd LRU recency for connected WebSocket clients (rate-limited >= 1000 ms). */
    void touchClientsLru(uint32_t currentMillis);

    PsychicWebSocketHandler* _handler = nullptr;
    WebServerManager* _webServer = nullptr;
    AuthManager* _authManager = nullptr;
    BikeSensorModule* _bikeSensors = nullptr;
    DiagnosticsModule* _diagnostics = nullptr;
#ifdef WITH_SESSION
    SessionManager* _sessionManager = nullptr;
#endif
#ifdef WITH_BLE
    HRMClient* _hrmClient = nullptr;
#endif
#ifdef WITH_SIGNAL_LOGGER
    SignalLogger* _signalLogger = nullptr;
#endif
    uint32_t _lastBroadcast = 0;
    uint32_t _lastLruTouchMs = 0;
#endif
    uint32_t _intervalMs = 500;      // ~2 Hz (matches FTMS notification cadence)
};

} // namespace echenon
