/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Calibration/CalibrationModule.cpp
 * Description: Implementation of CalibrationModule NVS config, REST API routes, portal tabs, and MCP tools.
 *
 * Exported Functions/Classes:
 * - CalibrationModule: Implements calibration lifecycle, config, routes, tabs, and MCP tools
 *
 *   Lifecycle:
 *   - begin():                        Wire wizard/recalibration UI to sensors and sync physics params
 *
 *   IConfigurable:
 *   - getConfigNamespace():           Return NVS namespace ("echenon")
 *   - getSchemaVersion():             Return configuration schema version (1)
 *   - applyConfig():                  Apply persisted NVS configuration JSON
 *   - serializeConfig():              Serialize active module configuration into JSON
 *   - resetConfig():                  Reset configuration and calibration state to defaults
 *
 *   IWebContributor:
 *   - registerRoutes():               Register calibration, power-table, diagnostics, and asset routes
 *   - registerTabs():                 Register Echenon portal navigation tabs
 *
 *   IMCPContributor:
 *   - registerMCPTools():             Register telemetry, calibration, power-table, smoothing, and rig tools
 */

#include "Calibration/CalibrationModule.hpp"
#include "Sensors/BikeSensorModule.hpp"
#include "Diagnostics/DiagnosticsModule.hpp"
#include "PowerModel/LevelMapping.hpp"
#include "PowerModel/PowerEngine.hpp"
#include "PowerModel/PowerTable.hpp"
#include "SignalMath/RunawayDetector.hpp"
#include "AppFoundation.h"

#include <cctype>
#include <cstring>
#include <string>

#ifdef WITH_FTMS
#include "Ble/FTMSServer.hpp"
#endif

#ifdef WITH_SIGNAL_LOGGER
#include "Diagnostics/SignalLogger.hpp"
#endif

#ifdef WITH_CALIBRATION_RIG
#include "Diagnostics/CalibrationRig.hpp"
#endif

#ifdef WITH_SESSION
#include "Session/SessionManager.hpp"
#endif

#ifdef WITH_BLE
#include "Ble/HRMClient.hpp"
#endif

#ifndef UNIT_TEST
#include "ConfigManager.hpp"
#include "AuthManager.hpp"
#include "Diagnostics/DiagnosticsRoutes.hpp"
#include "MCPServer/MCPToolRegistry.hpp"
#include <PsychicHttp.h>
#include <esp_log.h>
#ifdef BOARD_HEADER
#include <cstddef>
#include BOARD_HEADER
#endif
#include "utils/serveGzipAsset.hpp"
#include "include/portal_assets/calibration-wizard_js.hpp"
#include "include/portal_assets/recalibration_js.hpp"
#include "include/portal_assets/diagnostics_js.hpp"

static constexpr const char* TAG = "CalibrationModule";
#endif // !UNIT_TEST

namespace echenon {

// =============================================================================
// Lifecycle
// =============================================================================

void CalibrationModule::begin() {
    if (_bikeSensors) {
        _calibrationWizard.setResistanceSensor(&_bikeSensors->resistanceSensor());
        _recalibrationUI.setSensors(&_bikeSensors->resistanceSensor(), &_bikeSensors->cadenceSensor());
    }
    syncPhysicsCalibration();
}

void CalibrationModule::syncPhysicsCalibration() {
    if (!_bikeSensors) {
        return;
    }
    PowerEngine& engine = _bikeSensors->powerEngine();
    PowerPhysicsParams params = engine.getPhysicsParams();
    params.pot_min = _calibrationWizard.getPotMin();
    params.pot_max = _calibrationWizard.getPotMax();
    _recalibrationUI.applyToPhysicsParams(params);
    engine.setPhysicsParams(params);
}

// =============================================================================
// IConfigurable
// =============================================================================

const char* CalibrationModule::getConfigNamespace() const {
    return "echenon";
}

int CalibrationModule::getSchemaVersion() const {
    return 1;
}

void CalibrationModule::applyConfig(const JsonObject& config) {
    if (_bikeSensors && config["runaway_timeout_s"].is<int>()) {
        _bikeSensors->runawayDetector().setTimeoutSeconds(config["runaway_timeout_s"].as<uint16_t>());
    }
    if (config["cal_level_table"].is<JsonArrayConst>()) {
        JsonArrayConst tableArr = config["cal_level_table"].as<JsonArrayConst>();
        uint8_t lvl = 1;
        for (JsonVariantConst v : tableArr) {
            if (lvl <= 32) {
                _calibrationWizard.setTableEntry(lvl++, v.as<uint16_t>());
            }
        }
    }
    if (config["cal_recal_points"].is<JsonArrayConst>()) {
        JsonArrayConst ptsArr = config["cal_recal_points"].as<JsonArrayConst>();
        _recalibrationUI.reset();
        for (JsonObjectConst ptObj : ptsArr) {
            uint8_t lvl = ptObj["level"] | 0;
            float pwr = ptObj["power"] | 0.0f;
            uint8_t internal = ptObj["internal"] | 0;
            float cad = ptObj["cadence"] | 0.0f;
            uint16_t wiper = ptObj["wiper"] | 0;
            uint32_t ts = ptObj["timestamp"] | 0;
            _recalibrationUI.addPoint(lvl, pwr, internal, cad, wiper, ts);
        }
    }
    syncPhysicsCalibration();

    // Diagnostics persistence config
    if (config["save_rides_to_flash"].is<bool>()) {
        _saveRidesToFlash = config["save_rides_to_flash"].as<bool>();
    }
    if (config["diag_ride_cap_kb"].is<int>()) {
        uint32_t cap = config["diag_ride_cap_kb"].as<uint32_t>();
        if (cap < RidePersistence::MIN_CAP_KB) cap = RidePersistence::MIN_CAP_KB;
        if (cap > RidePersistence::MAX_CAP_KB) cap = RidePersistence::MAX_CAP_KB;
        _diagRideCapKb = cap;
    }
    if (_ridePersistence) {
        _ridePersistence->setEnabled(_saveRidesToFlash);
        _ridePersistence->setCapKb(_diagRideCapKb);
    }

#ifdef WITH_FTMS
    if (config["ftms_power_smooth_s"].is<float>()) {
        _ftmsPowerSmoothS = config["ftms_power_smooth_s"].as<float>();
        if (_ftmsPowerSmoothS < 0.0f) _ftmsPowerSmoothS = 0.0f;
        if (_ftmsPowerSmoothS > 10.0f) _ftmsPowerSmoothS = 10.0f;
        if (_ftmsServer) {
            _ftmsServer->setPowerSmoothingWindow(_ftmsPowerSmoothS);
        }
    }
#endif

#ifdef WITH_SIGNAL_LOGGER
    if (_signalLogger) {
        _signalLogger->applyConfig(config);
    }
#endif
}

void CalibrationModule::serializeConfig(JsonObject& config) const {
    if (_bikeSensors) {
        config["runaway_timeout_s"] = _bikeSensors->runawayDetector().getTimeoutSeconds();
    } else {
        config["runaway_timeout_s"] = RunawayDetector::DEFAULT_TIMEOUT_S;
    }
    JsonArray tableArr = config["cal_level_table"].to<JsonArray>();
    for (uint8_t l = 1; l <= 32; ++l) {
        tableArr.add(_calibrationWizard.getTableEntry(l));
    }
    JsonArray ptsArr = config["cal_recal_points"].to<JsonArray>();
    for (const auto& pt : _recalibrationUI.getPoints()) {
        JsonObject ptObj = ptsArr.add<JsonObject>();
        ptObj["level"] = pt.echelonLevel;
        ptObj["power"] = pt.reportedPower;
        ptObj["internal"] = pt.internalLevel;
        ptObj["cadence"] = pt.cadenceRPM;
        ptObj["wiper"] = pt.wiperCount;
        ptObj["timestamp"] = pt.timestamp;
    }
    config["save_rides_to_flash"] = _saveRidesToFlash;
    config["diag_ride_cap_kb"] = _diagRideCapKb;
#ifdef WITH_FTMS
    config["ftms_power_smooth_s"] = _ftmsPowerSmoothS;
#endif
#ifdef WITH_SIGNAL_LOGGER
    if (_signalLogger) {
        _signalLogger->serializeConfig(config);
    }
#endif
}

void CalibrationModule::resetConfig() {
    _calibrationWizard.reset();
    _recalibrationUI.reset();
    syncPhysicsCalibration();
    if (_bikeSensors) {
        _bikeSensors->runawayDetector().setTimeoutSeconds(RunawayDetector::DEFAULT_TIMEOUT_S);
    }
    _saveRidesToFlash = false;
    _diagRideCapKb = RidePersistence::DEFAULT_CAP_KB;
    if (_ridePersistence) {
        _ridePersistence->setEnabled(false);
        _ridePersistence->setCapKb(RidePersistence::DEFAULT_CAP_KB);
    }
#ifdef WITH_FTMS
    _ftmsPowerSmoothS = 0.0f;
    if (_ftmsServer) {
        _ftmsServer->setPowerSmoothingWindow(0.0f);
    }
#endif
#ifdef WITH_SIGNAL_LOGGER
    if (_signalLogger) {
        _signalLogger->resetConfig();
    }
#endif
}

// =============================================================================
// IWebContributor
// =============================================================================

void CalibrationModule::registerTabs(ITabRegistry& registry) {
    // Top-level "Echenon" tab — no script on parent (framework shows pills)
    registry.addTab(
        "Echenon",
        nullptr,
        50,
        "<polyline points=\"22 12 18 12 15 21 9 3 6 12 2 12\"></polyline>",
        nullptr
    );

    // Child pills under Echenon
    registry.addTab("Dashboard",     "Echenon", 10, nullptr, "/echenon-dashboard.js");
    registry.addTab("Stored Rides",  "Echenon", 30, nullptr, "/stored_rides.js");

    // Apps tab (order 60) with Feather "grid" icon
    registry.addTab(
        "Apps",
        nullptr,
        60,
        "<rect x=\"3\" y=\"3\" width=\"7\" height=\"7\"></rect>"
        "<rect x=\"14\" y=\"3\" width=\"7\" height=\"7\"></rect>"
        "<rect x=\"14\" y=\"14\" width=\"7\" height=\"7\"></rect>"
        "<rect x=\"3\" y=\"14\" width=\"7\" height=\"7\"></rect>",
        nullptr
    );

    // Sub-pills under Apps and System
    registry.addTab("Strava",         "Apps",    10, nullptr, "/upload_settings.js");
    registry.addTab("Intervals.icu",  "Apps",    20, nullptr, "/intervals_settings.js");
    registry.addTab("Wahoo Cloud",    "Apps",    30, nullptr, "/wahoo_settings.js");
    registry.addTab("Level Mapping", "System",  25, nullptr, "/calibration-wizard.js");
    registry.addTab("Power Tuning",  "System",  30, nullptr, "/recalibration.js");
    registry.addTab("Diagnostics",   "System",  35, nullptr, "/diagnostics.js");
}

#ifdef UNIT_TEST

void CalibrationModule::registerRoutes(PsychicHttpServer& server) {
    (void)server;
}

void CalibrationModule::registerMCPTools(MCPToolRegistry& registry) {
    (void)registry;
}

#else // !UNIT_TEST

void CalibrationModule::registerRoutes(PsychicHttpServer& server) {
#ifdef WITH_SIGNAL_LOGGER
    if (_signalLogger) {
        _signalLogger->registerRoutes(server, _authManager);
    }
#endif

    // Serve calibration wizard JavaScript
    server.on("/calibration-wizard.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response,
                              calibration_wizard_js_gz,
                              calibration_wizard_js_gz_len,
                              calibration_wizard_js_gz_etag,
                              "application/javascript");
    });

    // Serve recalibration JavaScript
    server.on("/recalibration.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response,
                              recalibration_js_gz,
                              recalibration_js_gz_len,
                              recalibration_js_gz_etag,
                              "application/javascript");
    });

    // Serve diagnostics JavaScript
    server.on("/diagnostics.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response,
                              diagnostics_js_gz,
                              diagnostics_js_gz_len,
                              diagnostics_js_gz_etag,
                              "application/javascript");
    });

    // Register diagnostics API routes (events + stored rides)
    if (_diagnostics && _ridePersistence && _authManager) {
        static DiagnosticsRoutes diagRoutes(*_diagnostics, *_ridePersistence);
        _diagRoutes = &diagRoutes;
        diagRoutes.registerRoutes(server, *_authManager);
    }

    // --- Calibration Wizard Endpoints ---
    server.on("/api/echenon/calibration/start", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        _calibrationWizard.start();
        JsonDocument doc;
        doc["success"] = true;
        doc["active"] = _calibrationWizard.isActive();
        doc["step"] = _calibrationWizard.getCurrentStep();
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

    server.on("/api/echenon/calibration/stop", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        _calibrationWizard.stop();
        JsonDocument doc;
        doc["success"] = true;
        doc["active"] = false;
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

    server.on("/api/echenon/calibration/record-level", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        const char* body = request->bodyCStr();
        JsonDocument inDoc;
        DeserializationError err = deserializeJson(inDoc, body ? body : "");
        if (err || !inDoc["level"].is<int>()) {
            return response->send(400, "application/json", "{\"success\":false,\"error\":\"Missing level parameter\"}");
        }
        uint8_t level = inDoc["level"].as<uint8_t>();
        bool ok = _calibrationWizard.recordLevel(level);
        if (ok) {
            syncPhysicsCalibration();
            if (_configManager) {
                _configManager->saveModuleConfig(this);
            }
        }
        JsonDocument outDoc;
        outDoc["success"] = ok;
        outDoc["step"] = _calibrationWizard.getCurrentStep();
        outDoc["complete"] = _calibrationWizard.isComplete();
        if (!ok) {
            outDoc["error"] = "Invalid level or calibration not active";
        }
        std::string out;
        serializeJson(outDoc, out);
        return response->send(ok ? 200 : 400, "application/json", out.c_str());
    });

    server.on("/api/echenon/calibration/reset", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        _calibrationWizard.reset();
        syncPhysicsCalibration();
        if (_configManager) {
            _configManager->saveModuleConfig(this);
        }
        return response->send(200, "application/json", "{\"success\":true,\"active\":false,\"pos_done\":false}");
    });

    server.on("/api/echenon/calibration/status", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        JsonDocument doc;
        doc["active"] = _calibrationWizard.isActive();
        doc["step"] = _calibrationWizard.getCurrentStep();
        doc["complete"] = _calibrationWizard.isComplete();
        doc["pos_done"] = _calibrationWizard.isPosDone();
        JsonArray tblArr = doc["table"].to<JsonArray>();
        const uint16_t* tbl = _calibrationWizard.getTable();
        for (int i = 0; i < 32; ++i) {
            tblArr.add(tbl[i]);
        }
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

    // --- Recalibration UI Endpoints ---
    server.on("/api/echenon/recalibration/point", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        const char* body = request->bodyCStr();
        JsonDocument inDoc;
        DeserializationError err = deserializeJson(inDoc, body ? body : "");
        if (err || !inDoc["level"].is<int>() || (!inDoc["power"].is<float>() && !inDoc["power"].is<int>())) {
            return response->send(400, "application/json", "{\"success\":false,\"error\":\"Missing level or power\"}");
        }
        uint8_t level = inDoc["level"].as<uint8_t>();
        float power = inDoc["power"].as<float>();
        bool ok = _recalibrationUI.addPoint(level, power);
        if (ok) {
            syncPhysicsCalibration();
            if (_configManager) {
                _configManager->saveModuleConfig(this);
            }
        }
        JsonDocument outDoc;
        outDoc["success"] = ok;
        outDoc["count"] = _recalibrationUI.getPointCount();
        if (!ok) {
            outDoc["error"] = "Failed to add point (invalid level or capacity reached)";
        }
        std::string out;
        serializeJson(outDoc, out);
        return response->send(ok ? 200 : 400, "application/json", out.c_str());
    });

    server.on("/api/echenon/recalibration/points", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        JsonDocument doc;
        doc["count"] = _recalibrationUI.getPointCount();
        doc["max"] = _recalibrationUI.getMaxPoints();
        JsonArray ptsArr = doc["points"].to<JsonArray>();
        for (const auto& pt : _recalibrationUI.getPoints()) {
            JsonObject obj = ptsArr.add<JsonObject>();
            obj["level"] = pt.echelonLevel;
            obj["power"] = pt.reportedPower;
            obj["internal"] = pt.internalLevel;
            obj["cadence"] = pt.cadenceRPM;
            obj["wiper"] = pt.wiperCount;
            obj["timestamp"] = pt.timestamp;
        }
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

    server.on("/api/echenon/recalibration/reset", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        _recalibrationUI.reset();
        syncPhysicsCalibration();
        if (_configManager) {
            _configManager->saveModuleConfig(this);
        }
        return response->send(200, "application/json", "{\"success\":true,\"count\":0}");
    });

    // --- Power Table Upload & Active Preview ---
    server.on("/api/echenon/power-table/upload", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        if (!_bikeSensors) {
            return response->send(503, "application/json", "{\"success\":false,\"error\":\"Sensor module unavailable\"}");
        }
        const char* body = request->bodyCStr();
        size_t len = request->contentLength();
        if (!body || len == 0) {
            return response->send(400, "application/json", "{\"success\":false,\"error\":\"Empty body\"}");
        }
        PowerTable newTable;
        bool ok = newTable.parseCSV(body, len);
        if (!ok) {
            return response->send(400, "application/json", "{\"success\":false,\"error\":\"Failed to parse CSV power table\"}");
        }
        _bikeSensors->powerEngine().setTable(newTable);
        return response->send(200, "application/json", "{\"success\":true,\"message\":\"Power table loaded\"}");
    });

    server.on("/api/echenon/power-table/active", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        if (!_bikeSensors) {
            return response->send(503, "application/json", "{\"success\":false,\"error\":\"Sensor module unavailable\"}");
        }
        const PowerTable& tbl = _bikeSensors->powerEngine().getTable();
        JsonDocument doc;
        doc["tier"] = static_cast<uint8_t>(tbl.tier);
        doc["id"] = tbl.id;
        doc["levels"] = POWER_TABLE_LEVELS;
        doc["rpm_bins"] = POWER_TABLE_RPM_BINS;
        doc["rpm_step"] = POWER_TABLE_RPM_STEP;
        doc["rpm_max"] = POWER_TABLE_RPM_MAX;
        JsonArray wattsArr = doc["watts"].to<JsonArray>();
        for (int l = 0; l < POWER_TABLE_LEVELS; ++l) {
            JsonArray rowArr = wattsArr.add<JsonArray>();
            for (int r = 0; r < POWER_TABLE_RPM_BINS; ++r) {
                rowArr.add(tbl.watts[l][r]);
            }
        }
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

#ifdef WITH_FTMS
    // --- GET /api/echenon/ftms-smoothing — current smoothing window ---
    server.on("/api/echenon/ftms-smoothing", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        JsonDocument doc;
        doc["ftms_power_smooth_s"] = _ftmsPowerSmoothS;
        std::string out;
        serializeJson(doc, out);
        return response->send(200, "application/json", out.c_str());
    });

    // --- POST /api/echenon/ftms-smoothing — set smoothing window ---
    server.on("/api/echenon/ftms-smoothing", HTTP_POST, [this](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (_authManager && !_authManager->checkPortalAuth(request, response)) {
            return ESP_OK;
        }
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, request->body());
        if (err || !doc["ftms_power_smooth_s"].is<float>()) {
            return response->send(400, "application/json",
                                  "{\"error\":\"Missing ftms_power_smooth_s (float)\"}");
        }
        float val = doc["ftms_power_smooth_s"].as<float>();
        if (val < 0.0f) val = 0.0f;
        if (val > 10.0f) val = 10.0f;
        _ftmsPowerSmoothS = val;
        if (_ftmsServer) {
            _ftmsServer->setPowerSmoothingWindow(val);
        }
        // Persist via ConfigManager
        if (_configManager) {
            _configManager->saveModuleConfig(this);
        }
        JsonDocument resp;
        resp["success"] = true;
        resp["ftms_power_smooth_s"] = _ftmsPowerSmoothS;
        std::string out;
        serializeJson(resp, out);
        return response->send(200, "application/json", out.c_str());
    });
#endif
}

#ifdef WITH_CALIBRATION_RIG
namespace {
void trimAscii(std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    if (start == 0 && end == s.size()) {
        return;
    }
    s = s.substr(start, end - start);
}
} // namespace
#endif

// =============================================================================
// IMCPContributor
// =============================================================================

void CalibrationModule::registerMCPTools(MCPToolRegistry& registry) {
    // 1. echenon_get_telemetry (read-only)
    registry.addTool(
        "echenon_get_telemetry",
        "Get current Echenon bike telemetry, resistance levels, calibration state, and session status",
        [](void* ctx, JsonObject& /*params*/, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            const float cadence = self->_bikeSensors ? self->_bikeSensors->getCadenceRPM() : 0.0f;
            const float power = self->_bikeSensors ? self->_bikeSensors->getPowerWatts() : 0.0f;
            const float speedKph = (cadence > 0.0f && power > 0.0f)
                ? PowerEngine::computeVirtualSpeedKph(power)
                : 0.0f;

            uint8_t liveHr = 0;
#ifdef WITH_BLE
            if (self->_hrmClient) {
                liveHr = self->_hrmClient->getHeartRateBpm();
            }
#endif
#ifdef WITH_SESSION
            if (liveHr == 0 && self->_sessionManager != nullptr) {
                liveHr = self->_sessionManager->getHeartRateBpm();
            }
            const char* sessionState = (self->_sessionManager != nullptr)
                ? sessionStateToString(self->_sessionManager->getState())
                : "IDLE";
#else
            const char* sessionState = "IDLE";
#endif
            result["cadence_rpm"] = cadence;
            result["power_watts"] = power;
            result["speed_kph"] = speedKph;
            result["hr"] = liveHr;
            result["level_echelon"] = self->_bikeSensors ? self->_bikeSensors->getEchelonLevel() : 1;
            result["level_internal"] = self->_bikeSensors ? self->_bikeSensors->getInternalLevel() : 0;
            result["continuous_level"] = self->_bikeSensors ? self->_bikeSensors->getContinuousLevel() : 1.0f;
            result["p_tilde"] = self->_bikeSensors ? self->_bikeSensors->getNormalizedPosition() : 0.0f;
            result["pot_filtered"] = self->_bikeSensors ? self->_bikeSensors->getFilteredWiper() : 0;
            result["pos_done"] = self->_calibrationWizard.isPosDone();
            result["session_state"] = sessionState;
            result["runaway"] = self->_bikeSensors ? self->_bikeSensors->runawayDetector().isRunaway() : false;
        },
        this,
        /*mutatesState=*/false
    );

    // 2. echenon_calibration (mutatesState = true)
    registry.addTool(
        "echenon_calibration",
        "Control Echenon resistance level calibration wizard (start, stop, record, reset)",
        mcp_schemas::kCalibrationSchemaJson,
        [](void* ctx, JsonObject& params, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            const char* action = params["action"] | "";
            if (strcmp(action, "start") == 0) {
                self->_calibrationWizard.start();
            } else if (strcmp(action, "stop") == 0) {
                self->_calibrationWizard.stop();
            } else if (strcmp(action, "record") == 0) {
                if (!params["level"].is<int>()) {
                    result["isError"] = true;
                    result["error"] = "Missing or invalid level (1-32)";
                } else {
                    int lvl = params["level"].as<int>();
                    if (lvl < 1 || lvl > 32 || !self->_calibrationWizard.recordLevel(static_cast<uint8_t>(lvl))) {
                        result["isError"] = true;
                        result["error"] = "Invalid level or calibration not active";
                    } else {
                        self->syncPhysicsCalibration();
                        if (self->_configManager) {
                            self->_configManager->saveModuleConfig(self);
                        }
                    }
                }
            } else if (strcmp(action, "reset") == 0) {
                self->_calibrationWizard.reset();
                self->syncPhysicsCalibration();
                if (self->_configManager) {
                    self->_configManager->saveModuleConfig(self);
                }
            } else {
                result["isError"] = true;
                result["error"] = "Unknown action (expected start, stop, record, or reset)";
            }
            result["active"] = self->_calibrationWizard.isActive();
            result["step"] = self->_calibrationWizard.getCurrentStep();
            result["complete"] = self->_calibrationWizard.isComplete();
            result["pos_done"] = self->_calibrationWizard.isPosDone();
        },
        this,
        /*mutatesState=*/true
    );

    // 3. echenon_recalibration (mutatesState = true)
    registry.addTool(
        "echenon_recalibration",
        "Manage Echenon power recalibration reference points (add_point, reset)",
        mcp_schemas::kRecalibrationSchemaJson,
        [](void* ctx, JsonObject& params, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            const char* action = params["action"] | "";
            if (strcmp(action, "add_point") == 0) {
                if (!params["level"].is<int>() || (!params["power"].is<float>() && !params["power"].is<int>())) {
                    result["isError"] = true;
                    result["error"] = "Missing level or power";
                } else {
                    uint8_t lvl = params["level"].as<uint8_t>();
                    float pwr = params["power"].as<float>();
                    if (!self->_recalibrationUI.addPoint(lvl, pwr)) {
                        result["isError"] = true;
                        result["error"] = "Failed to add point (invalid level or capacity reached)";
                    } else {
                        self->syncPhysicsCalibration();
                        if (self->_configManager) {
                            self->_configManager->saveModuleConfig(self);
                        }
                    }
                }
            } else if (strcmp(action, "reset") == 0) {
                self->_recalibrationUI.reset();
                self->syncPhysicsCalibration();
                if (self->_configManager) {
                    self->_configManager->saveModuleConfig(self);
                }
            } else {
                result["isError"] = true;
                result["error"] = "Unknown action (expected add_point or reset)";
            }
            result["count"] = self->_recalibrationUI.getPointCount();
            result["max"] = self->_recalibrationUI.getMaxPoints();
        },
        this,
        /*mutatesState=*/true
    );

    // 4. echenon_upload_power_table (mutatesState = true)
    registry.addTool(
        "echenon_upload_power_table",
        "Upload a custom CSV power table into the active PowerEngine",
        mcp_schemas::kUploadPowerTableSchemaJson,
        [](void* ctx, JsonObject& params, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            if (!self->_bikeSensors) {
                result["isError"] = true;
                result["error"] = "Sensor module unavailable";
                return;
            }
            const char* csv = params["csv"] | "";
            size_t len = csv ? strlen(csv) : 0;
            if (len == 0) {
                result["isError"] = true;
                result["error"] = "Empty CSV string";
                return;
            }
            PowerTable newTable;
            if (!newTable.parseCSV(csv, len)) {
                result["isError"] = true;
                result["error"] = "Failed to parse CSV power table";
                return;
            }
            self->_bikeSensors->powerEngine().setTable(newTable);
            result["success"] = true;
        },
        this,
        /*mutatesState=*/true
    );

#ifdef WITH_FTMS
    // 5. echenon_set_ftms_smoothing (mutatesState = true)
    registry.addTool(
        "echenon_set_ftms_smoothing",
        "Set FTMS BLE power smoothing window in seconds (0-10)",
        mcp_schemas::kSetFtmsSmoothingSchemaJson,
        [](void* ctx, JsonObject& params, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            if (!params["seconds"].is<float>() && !params["seconds"].is<int>()) {
                result["isError"] = true;
                result["error"] = "Missing or non-numeric seconds parameter";
                return;
            }
            float val = params["seconds"].as<float>();
            if (val < 0.0f) val = 0.0f;
            if (val > 10.0f) val = 10.0f;
            self->_ftmsPowerSmoothS = val;
            if (self->_ftmsServer) {
                self->_ftmsServer->setPowerSmoothingWindow(val);
            }
            if (self->_configManager) {
                self->_configManager->saveModuleConfig(self);
            }
            result["ftms_power_smooth_s"] = self->_ftmsPowerSmoothS;
        },
        this,
        /*mutatesState=*/true
    );
#endif

#ifdef WITH_CALIBRATION_RIG
    // 6. echenon_rig_status (read-only)
    registry.addTool(
        "echenon_rig_status",
        "Get CalibrationRig state machine, potentiometer, GPIO, and ADC diagnostic status",
        [](void* ctx, JsonObject& /*params*/, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            if (!self->_calibrationRig) {
                result["isError"] = true;
                result["error"] = "CalibrationRig unavailable";
                return;
            }
            const char* stateStr = "IDLE";
            switch (self->_calibrationRig->getState()) {
                case CalibrationRig::State::IDLE:    stateStr = "IDLE"; break;
                case CalibrationRig::State::SEEKING: stateStr = "SEEKING"; break;
                case CalibrationRig::State::SETTLED: stateStr = "SETTLED"; break;
                case CalibrationRig::State::ERROR:   stateStr = "ERROR"; break;
            }
            result["state"] = stateStr;
            result["level"] = self->_calibrationRig->getCurrentLevel();
            result["target"] = self->_calibrationRig->getTargetLevel();
            result["cadence"] = self->_calibrationRig->getCadenceRPM();
            result["steps_remaining"] = self->_calibrationRig->getStepsRemaining();
            result["settle_timeout"] = self->_calibrationRig->didSettleTimeout();

            const uint16_t potFilt = self->_bikeSensors ? self->_bikeSensors->getFilteredWiper() : 0;
            result["pot"] = potFilt;
            result["derived_level"] = LevelMapping::wiperToEchelon(potFilt);

            JsonObject gpio = result["gpio"].to<JsonObject>();
            gpio["enc_a_pin"] = PIN_RIG_ENC_A;
            gpio["enc_a_val"] = digitalRead(PIN_RIG_ENC_A);
            gpio["enc_b_pin"] = PIN_RIG_ENC_B;
            gpio["enc_b_val"] = digitalRead(PIN_RIG_ENC_B);
            gpio["cad_pin"] = PIN_RIG_CADENCE;
            gpio["cad_val"] = digitalRead(PIN_RIG_CADENCE);

            JsonObject adc = result["adc"].to<JsonObject>();
            adc["pot_raw"] = analogRead(PIN_POT_WIPER);
            adc["cad_sense"] = analogRead(PIN_CADENCE);
            adc["enc_vcc"] = analogRead(PIN_KNOB_ENC_VCC);
            adc["enc_a_sense"] = analogRead(PIN_KNOB_ENC_A);
            adc["enc_b_sense"] = analogRead(PIN_KNOB_ENC_B);

            std::string statusLine = self->_calibrationRig->handleStatus();
            trimAscii(statusLine);
            result["status_line"] = statusLine.c_str();
        },
        this,
        /*mutatesState=*/false
    );

    // 7. echenon_rig_command (mutatesState = true)
    registry.addTool(
        "echenon_rig_command",
        "Send a control command (SET, HOME, STOP, STATUS) to the CalibrationRig",
        mcp_schemas::kRigCommandSchemaJson,
        [](void* ctx, JsonObject& params, JsonObject& result) {
            auto* self = static_cast<CalibrationModule*>(ctx);
            if (!self->_calibrationRig) {
                result["isError"] = true;
                result["error"] = "CalibrationRig unavailable";
                return;
            }
            std::string cmd = params["command"] | "";
            trimAscii(cmd);
            if (cmd.empty()) {
                result["isError"] = true;
                result["error"] = "ERROR empty command";
                return;
            }
            self->_calibrationRig->handleCommand(cmd);
            result["command"] = cmd.c_str();
            std::string statusLine = self->_calibrationRig->handleStatus();
            trimAscii(statusLine);
            result["status_line"] = statusLine.c_str();
        },
        this,
        /*mutatesState=*/true
    );
    ESP_LOGI(TAG, "Registered MCP tools: echenon_get_telemetry, echenon_calibration, echenon_recalibration, echenon_upload_power_table, echenon_set_ftms_smoothing, echenon_rig_status, echenon_rig_command");
#else
    ESP_LOGI(TAG, "Registered MCP tools: echenon_get_telemetry, echenon_calibration, echenon_recalibration, echenon_upload_power_table, echenon_set_ftms_smoothing");
#endif
}

#endif // UNIT_TEST

} // namespace echenon
