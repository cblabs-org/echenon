/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Telemetry/LiveFeed.cpp
 * Description: Implementation of WebSocket telemetry JSON formatting, broadcast rate limiting, and IWebContributor routes.
 *
 * Exported Classes:
 * - LiveFeed: Implements WebSocket telemetry broadcasting and /api/echenon/live endpoint
 *
 *   Own Public API:
 *   - formatLiveFeedJson():              Format 14-field /ws/echenon/live JSON frame
 *   - setIntervalMs() / getIntervalMs(): Configure or query broadcast interval (ms)
 *   - setHandler() / setWebServerManager(): Bind WS handler and client LRU manager
 *   - tick():                            Broadcast core, extended, or full telemetry frames
 *
 *   IWebContributor:
 *   - registerRoutes() / registerTabs(): Register WS/HTTP routes and dashboard JS asset
 */

#include "Telemetry/LiveFeed.hpp"
#include "AppFoundation.h"

#include <cstdio>

#ifndef UNIT_TEST
#include "AuthManager.hpp"
#include "WebServer.hpp"
#include "Sensors/BikeSensorModule.hpp"
#include "PowerModel/PowerEngine.hpp"
#include "Diagnostics/DiagnosticsModule.hpp"
#ifdef WITH_SESSION
#include "Session/SessionManager.hpp"
#endif
#ifdef WITH_BLE
#include "Ble/HRMClient.hpp"
#endif
#ifdef WITH_SIGNAL_LOGGER
#include "Diagnostics/SignalLogger.hpp"
#endif
#include <ArduinoJson.h>
#include <PsychicClient.h>
#include <PsychicHttp.h>
#include <PsychicWebSocket.h>
#include "utils/serveGzipAsset.hpp"
#include "include/portal_assets/echenon-dashboard_js.hpp"
#endif

namespace echenon {

// =============================================================================
// Unconditional Helpers (Native-Testable)
// =============================================================================

std::string LiveFeed::formatLiveFeedJson(float cadenceRpm,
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
                                         uint8_t hrBpm) {
    const char* safeState = (sessionState && sessionState[0] != '\0') ? sessionState : "IDLE";
    char buf[384];
    int len = std::snprintf(
        buf,
        sizeof(buf),
        "{\"cadence_rpm\":%.1f,\"level_echelon\":%u,\"level_i\":%u,\"power_watts\":%.1f,"
        "\"pot_adc\":%u,\"motor_dir\":%d,\"encoder_delta\":%ld,\"runaway\":%s,"
        "\"peloton_resistance\":%u,\"speed_kph\":%.1f,\"session_state\":\"%s\","
        "\"session_elapsed_s\":%lu,\"hr\":%u,\"timestamp_ms\":%lu}",
        static_cast<double>(cadenceRpm),
        static_cast<unsigned int>(levelEchelon),
        static_cast<unsigned int>(levelInternal),
        static_cast<double>(powerWatts),
        static_cast<unsigned int>(potAdc),
        static_cast<int>(motorDir),
        static_cast<long>(encoderDelta),
        runaway ? "true" : "false",
        static_cast<unsigned int>(pelotonResistance),
        static_cast<double>(speedKph),
        safeState,
        static_cast<unsigned long>(sessionElapsedS),
        static_cast<unsigned int>(hrBpm),
        static_cast<unsigned long>(currentMillis));

    if (len <= 0) {
        return "{}";
    }
    size_t outLen = (static_cast<size_t>(len) < sizeof(buf))
                        ? static_cast<size_t>(len)
                        : (sizeof(buf) - 1);
    return std::string(buf, outLen);
}

void LiveFeed::setIntervalMs(uint32_t ms) {
    _intervalMs = ms;
}

uint32_t LiveFeed::getIntervalMs() const {
    return _intervalMs;
}

void LiveFeed::registerTabs(ITabRegistry& registry) {
    (void)registry;
}

#ifdef UNIT_TEST

void LiveFeed::registerRoutes(PsychicHttpServer& server) {
    (void)server;
}

#else // !UNIT_TEST

void LiveFeed::registerRoutes(PsychicHttpServer& server) {
    // Create WS handler on the endpoint
    static PsychicWebSocketHandler wsHandler;
    server.on("/ws/echenon/live", &wsHandler);
    setHandler(&wsHandler);

    // Serve dashboard JavaScript
    server.on("/echenon-dashboard.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response,
                              echenon_dashboard_js_gz,
                              echenon_dashboard_js_gz_len,
                              echenon_dashboard_js_gz_etag,
                              "application/javascript");
    });

    // Live ride telemetry + optional signal logger stats
    server.on("/api/echenon/live", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        JsonDocument doc;
        doc["timestamp_ms"] = millis();

        const float cadence = _bikeSensors ? _bikeSensors->getCadenceRPM() : 0.0f;
        const float power = _bikeSensors ? _bikeSensors->getPowerWatts() : 0.0f;
        float speedKph = 0.0f;
        if (cadence > 0.0f && power > 0.0f) {
            speedKph = PowerEngine::computeVirtualSpeedKph(power);
        }
        doc["cadence_rpm"] = cadence;
        doc["power_watts"] = power;
        doc["speed_kph"] = speedKph;

        uint8_t liveHr = 0;
#ifdef WITH_BLE
        if (_hrmClient) {
            liveHr = _hrmClient->getHeartRateBpm();
        }
#endif
#ifdef WITH_SESSION
        if (liveHr == 0 && _sessionManager != nullptr) {
            liveHr = _sessionManager->getHeartRateBpm();
        }
        if (_sessionManager != nullptr) {
            doc["session_state"] = sessionStateToString(_sessionManager->getState());
            doc["session_elapsed_s"] = _sessionManager->getElapsedSec();
        } else {
            doc["session_state"] = "IDLE";
            doc["session_elapsed_s"] = 0;
        }
#else
        doc["session_state"] = "IDLE";
        doc["session_elapsed_s"] = 0;
#endif
        doc["hr"] = liveHr;
        doc["level_echelon"] = _bikeSensors ? _bikeSensors->getEchelonLevel() : 1;
        doc["level_i"] = _bikeSensors ? _bikeSensors->getInternalLevel() : 0;
        doc["runaway"] = _bikeSensors ? _bikeSensors->runawayDetector().isRunaway() : false;

#ifdef WITH_SIGNAL_LOGGER
        if (_signalLogger) {
            const DecimationRow* buf = _signalLogger->getRideLogBuffer();
            const size_t count = _signalLogger->getRideLogCount();
            const size_t head = _signalLogger->getRideLogHead();
            const size_t events = _signalLogger->getEventLogCount();

            DecimationRow row;
            if (count > 0 && buf != nullptr) {
                constexpr size_t kRideLogMax = SignalLogger::rideLogCapacity(); // Decimated ride log ring capacity
                const size_t lastIdx = (head + kRideLogMax - 1) % kRideLogMax;
                row = buf[lastIdx];
            } else {
                row = _signalLogger->getCurrentRow();
            }

            doc["event_count"] = events;
            JsonArray channels = doc["channels"].to<JsonArray>();
            static const int live_adc_channels[] = {0, 1, 2, 3, 4, 5, 6, 9};
            for (int s = 0; s < 8; s++) {
                JsonObject chObj = channels.add<JsonObject>();
                chObj["ch"] = live_adc_channels[s];
                chObj["min"] = (row.channels[s].min_val == 0xFFFF) ? 0 : row.channels[s].min_val;
                const uint32_t mean = (row.channels[s].count > 0) ? (row.channels[s].sum / row.channels[s].count) : 0;
                chObj["mean"] = mean;
                chObj["max"] = row.channels[s].max_val;
            }
        }
#endif

        std::string res;
        serializeJson(doc, res);
        return response->send(200, "application/json", res.c_str());
    });
}

void LiveFeed::setHandler(PsychicWebSocketHandler* handler) {
    _handler = handler;
}

void LiveFeed::setWebServerManager(WebServerManager* webServer) {
    _webServer = webServer;
}

void LiveFeed::touchClientsLru(uint32_t currentMillis) {
    if (_webServer == nullptr || _handler == nullptr) {
        return;
    }

    if (_lastLruTouchMs != 0 && (currentMillis - _lastLruTouchMs) < 1000U) {
        return;
    }
    _lastLruTouchMs = currentMillis;

    for (PsychicClient* client : _handler->getClientList()) {
        if (client != nullptr) {
            _webServer->touchClientLru(client->socket());
        }
    }
}

void LiveFeed::tick(uint32_t currentMillis,
                    float cadenceRPM,
                    uint8_t echelonLevel,
                    uint8_t internalLevel,
                    float powerWatts,
                    uint16_t potAdc,
                    int8_t motorDir,
                    int32_t encoderDelta,
                    bool runaway,
                    uint8_t pelotonResistance,
                    float speedKph) {
    if (_handler == nullptr) {
        return;
    }

    if (_lastBroadcast != 0 && (currentMillis - _lastBroadcast) < _intervalMs) {
        return;
    }

    _lastBroadcast = currentMillis;

    // Avoid formatting JSON when no clients are connected
    if (_handler->count() == 0) {
        return;
    }

    char buf[320];
    int len = snprintf(buf, sizeof(buf),
        "{\"cadence_rpm\":%.1f,\"level_echelon\":%u,\"level_i\":%u,\"power_watts\":%.1f,\"pot_adc\":%u,\"motor_dir\":%d,\"encoder_delta\":%ld,\"runaway\":%s,\"peloton_resistance\":%u,\"speed_kph\":%.1f,\"timestamp_ms\":%lu}",
        (double)cadenceRPM,
        (unsigned int)echelonLevel,
        (unsigned int)internalLevel,
        (double)powerWatts,
        (unsigned int)potAdc,
        (int)motorDir,
        (long)encoderDelta,
        runaway ? "true" : "false",
        (unsigned int)pelotonResistance,
        (double)speedKph,
        (unsigned long)currentMillis);

    if (len > 0 && len < (int)sizeof(buf)) {
        _handler->sendAll(buf);
        touchClientsLru(currentMillis);
    }
}

void LiveFeed::tick(uint32_t currentMillis,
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
                    uint8_t hrBpm) {
    if (_handler == nullptr) {
        return;
    }

    if (_lastBroadcast != 0 && (currentMillis - _lastBroadcast) < _intervalMs) {
        return;
    }

    _lastBroadcast = currentMillis;

    // Avoid formatting JSON when no clients are connected
    if (_handler->count() == 0) {
        return;
    }

    char buf[512];
    int len = snprintf(buf, sizeof(buf),
        "{\"cadence_rpm\":%.1f,\"level_echelon\":%u,\"level_i\":%u,\"power_watts\":%.1f,\"pot_adc\":%u,\"motor_dir\":%d,\"encoder_delta\":%ld,\"runaway\":%s,\"peloton_resistance\":%u,\"speed_kph\":%.1f,\"timestamp_ms\":%lu,\"ses\":\"%s\",\"ses_s\":%lu,\"hr\":%u}",
        (double)cadenceRPM,
        (unsigned int)echelonLevel,
        (unsigned int)internalLevel,
        (double)powerWatts,
        (unsigned int)potAdc,
        (int)motorDir,
        (long)encoderDelta,
        runaway ? "true" : "false",
        (unsigned int)pelotonResistance,
        (double)speedKph,
        (unsigned long)currentMillis,
        sessionState ? sessionState : "IDLE",
        (unsigned long)sessionElapsedS,
        (unsigned int)hrBpm);

    if (len > 0 && len < (int)sizeof(buf)) {
        _handler->sendAll(buf);
        touchClientsLru(currentMillis);
    }
}

void LiveFeed::tick(float cadenceRpm,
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
                    uint8_t hrBpm) {
    tick(currentMillis, cadenceRpm, levelEchelon, levelInternal, powerWatts,
         potAdc, motorDir, encoderDelta, runaway, pelotonResistance, speedKph,
         sessionState, sessionElapsedS, hrBpm);
}

void LiveFeed::tick(uint32_t currentMillis,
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
                    bool calibrated) {
    if (_handler == nullptr) {
        return;
    }

    if (_lastBroadcast != 0 && (currentMillis - _lastBroadcast) < _intervalMs) {
        return;
    }

    _lastBroadcast = currentMillis;

    // Avoid formatting JSON when no clients are connected
    if (_handler->count() == 0) {
        return;
    }

    char buf[512];
    int len = snprintf(buf, sizeof(buf),
        "{\"cadence_rpm\":%.1f,\"level_echelon\":%u,\"level_i\":%u,\"power_watts\":%.1f,\"pot_adc\":%u,\"motor_dir\":%d,\"encoder_delta\":%ld,\"runaway\":%s,\"peloton_resistance\":%u,\"speed_kph\":%.1f,\"timestamp_ms\":%lu,\"ses\":\"%s\",\"ses_s\":%lu,\"hr\":%u,\"pot_raw\":%u,\"pot_filt\":%.1f,\"p_tilde\":%.3f,\"cad_us\":%lu,\"cad_pin\":%s,\"enc_vcc\":%u,\"mot_p\":%u,\"mot_n\":%u,\"ble_conn\":%s,\"cal\":%s}",
        (double)cadenceRPM,
        (unsigned int)echelonLevel,
        (unsigned int)internalLevel,
        (double)powerWatts,
        (unsigned int)potAdc,
        (int)motorDir,
        (long)encoderDelta,
        runaway ? "true" : "false",
        (unsigned int)pelotonResistance,
        (double)speedKph,
        (unsigned long)currentMillis,
        sessionState ? sessionState : "IDLE",
        (unsigned long)sessionElapsedS,
        (unsigned int)hrBpm,
        (unsigned int)potRaw,
        (double)potFiltered,
        (double)pTilde,
        (unsigned long)cadenceIntervalUs,
        cadencePin ? "true" : "false",
        (unsigned int)encVcc,
        (unsigned int)motorSenseP,
        (unsigned int)motorSenseN,
        bleConnected ? "true" : "false",
        calibrated ? "true" : "false");

    if (len > 0 && len < (int)sizeof(buf)) {
        _handler->sendAll(buf);
        touchClientsLru(currentMillis);
    }
}

#endif // UNIT_TEST

} // namespace echenon
