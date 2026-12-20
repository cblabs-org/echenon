/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/UploadRoutes.cpp
 * Description: Implementation of Strava, Intervals.icu, Wahoo, and multi-sink upload REST endpoints and portal assets.
 *
 * Exported Functions/Classes:
 * - UploadRoutes: Implements upload service REST handlers and portal route registration
 *
 *   IWebContributor:
 *   - registerTabs():   No-op tab registration (settings live in Setup pill)
 *   - registerRoutes(): Register upload REST endpoints and settings JS assets
 *
 *   Own Public API:
 *   - handleGetStravaStatus() / handleSaveStravaCredentials() / handleGetStravaAuthUrl() / handleStravaCallback() / handleStravaDisconnect(): Strava handlers
 *   - handleGetUploadSinks() / handleGetUploadStatus(): Multi-sink status handlers
 *   - handleGetIntervalsStatus() / handleSaveIntervalsCredentials() / handleTestIntervalsConnection() / handleIntervalsDisconnect(): Intervals.icu handlers
 *   - handleGetWahooStatus() / handleSaveWahooCredentials() / handleGetWahooAuthUrl() / handleWahooCallback() / handleWahooDisconnect(): Wahoo handlers
 */

#include "Upload/UploadRoutes.hpp"
#include "AppFoundation.h"

#include <ArduinoJson.h>
#include <cctype>
#include <cstdio>
#include <ctime>

#ifndef UNIT_TEST
#include <Arduino.h>
#include <PsychicHttp.h>
#include "AuthManager.hpp"
#include "ConfigManager.hpp"
#include "utils/serveGzipAsset.hpp"
#include "include/portal_assets/upload_settings_js.hpp"
#include "include/portal_assets/intervals_settings_js.hpp"
#include "include/portal_assets/wahoo_settings_js.hpp"
#endif

namespace echenon {

// =============================================================================
// Strava OAuth2 & Credentials Handlers (Native-Testable)
// =============================================================================

UploadRoutes::HttpResponse UploadRoutes::handleGetStravaStatus(uint32_t now_epoch_s) const {
    HttpResponse resp;
    JsonDocument doc;

    bool configured    = (_stravaUploader != nullptr) && _stravaUploader->isConfigured();
    bool authenticated = (_stravaUploader != nullptr) && _stravaUploader->isAuthenticated();
    bool tokenValid    = (_stravaUploader != nullptr) && _stravaUploader->isTokenValid(now_epoch_s);

    doc["configured"]    = configured;
    doc["authenticated"] = authenticated;
    doc["connected"]     = authenticated;
    doc["token_valid"]   = tokenValid;
    doc["client_id"]     = (_stravaUploader != nullptr) ? _stravaUploader->getClientId() : "";
    doc["athlete_name"]  = (_stravaUploader != nullptr) ? _stravaUploader->getAthleteName() : "";
    doc["expires_at"]    = (_stravaUploader != nullptr) ? _stravaUploader->getTokenExpiresAt() : 0u;
    doc["auto_upload"]   = (_uploadQueue != nullptr) ? _uploadQueue->isAutoUploadEnabled() : true;
    doc["queue_size"]    = (_uploadQueue != nullptr) ? _uploadQueue->getQueueSize() : 0u;
    doc["queue_depth"]   = (_uploadQueue != nullptr) ? _uploadQueue->getQueueSize() : 0u;
    doc["pending_count"] = (_uploadQueue != nullptr) ? _uploadQueue->getPendingCount() : 0u;

    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleSaveStravaCredentials(const std::string& json_body) {
    HttpResponse resp;
    JsonDocument inDoc;
    DeserializationError err = deserializeJson(inDoc, json_body);
    if (err || !inDoc.is<JsonObject>()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Invalid JSON body";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    std::string clientId     = inDoc["client_id"] | "";
    std::string clientSecret = inDoc["client_secret"] | "";

    if (clientId.empty() || clientSecret.empty()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "client_id and client_secret are required";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (_stravaUploader == nullptr) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "StravaUploader not initialized";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (!_stravaUploader->setClientCredentials(clientId, clientSecret)) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Failed to store Strava credentials";
        serializeJson(errDoc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_stravaUploader);
    }
#endif

    JsonDocument outDoc;
    outDoc["ok"]         = true;
    outDoc["configured"] = _stravaUploader->isConfigured();
    outDoc["client_id"]  = _stravaUploader->getClientId();
    serializeJson(outDoc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleGetStravaAuthUrl(const std::string& redirect_uri,
                                                                uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_stravaUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "StravaUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    std::string url = _stravaUploader->buildAuthorizeUrl(redirect_uri, now_ms);
    if (url.empty()) {
        resp.status_code = 400;
        doc["ok"] = false;
        doc["error"] = "Strava client_id not configured or invalid redirect_uri";
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]            = true;
    doc["url"]           = url;
    doc["authorize_url"] = url;
    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleStravaCallback(const std::string& code,
                                                              const std::string& state,
                                                              uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_stravaUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "StravaUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_stravaUploader->validateAndConsumeState(state, now_ms)) {
        resp.status_code = 403;
        doc["ok"] = false;
        doc["error"] = "Invalid or expired OAuth state";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (code.empty()) {
        resp.status_code = 400;
        doc["ok"] = false;
        doc["error"] = "Missing authorization code";
        serializeJson(doc, resp.body);
        return resp;
    }

    std::string errMsg;
    UploadStageResult res = _stravaUploader->exchangeAuthCode(code, 5000, errMsg);
    if (res != UploadStageResult::SUCCESS) {
        resp.status_code = 502;
        doc["ok"] = false;
        doc["error"] = errMsg.empty() ? "Token exchange failed" : errMsg;
        serializeJson(doc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_stravaUploader);
    }
#endif

    doc["ok"]            = true;
    doc["authenticated"] = _stravaUploader->isAuthenticated();
    doc["athlete_name"]  = _stravaUploader->getAthleteName();
    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleStravaDisconnect() {
    HttpResponse resp;
    JsonDocument doc;

    if (_stravaUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "StravaUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    _stravaUploader->disconnect();

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_stravaUploader);
    }
#endif

    doc["ok"]            = true;
    doc["authenticated"] = false;
    serializeJson(doc, resp.body);
    return resp;
}

// =============================================================================
// Multi-Sink Upload Status Handlers (Native-Testable)
// =============================================================================

UploadRoutes::HttpResponse UploadRoutes::handleGetUploadSinks() const {
    HttpResponse resp;
    JsonDocument doc;
    JsonArray sinksArr = doc["sinks"].to<JsonArray>();

    if (_uploadQueue != nullptr) {
        for (size_t i = 0; i < _uploadQueue->getSinkCount(); ++i) {
            IUploader* sink = _uploadQueue->getSink(i);
            if (sink == nullptr) continue;
            JsonObject sObj = sinksArr.add<JsonObject>();
            sObj["service_id"]    = sink->serviceId();
            sObj["name"]          = sink->name();
            sObj["configured"]    = sink->isConfigured();
            sObj["authenticated"] = sink->isAuthenticated();
            sObj["enabled"]       = sink->isEnabled();
        }
    }

    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleGetUploadStatus() const {
    HttpResponse resp;
    JsonDocument doc;

    doc["pending_count"] = (_uploadQueue != nullptr) ? static_cast<uint32_t>(_uploadQueue->getPendingCount()) : 0u;

    JsonArray sinksArr = doc["sinks"].to<JsonArray>();
    if (_uploadQueue != nullptr) {
        for (size_t i = 0; i < _uploadQueue->getSinkCount(); ++i) {
            IUploader* sink = _uploadQueue->getSink(i);
            if (sink == nullptr) continue;
            JsonObject sObj = sinksArr.add<JsonObject>();
            sObj["service_id"]    = sink->serviceId();
            sObj["configured"]    = sink->isConfigured();
            sObj["authenticated"] = sink->isAuthenticated();
            sObj["enabled"]       = sink->isEnabled();
        }
    }

    // Aggregate last_error: pick the most recent error from any job in the queue
    std::string lastError;
    if (_uploadQueue != nullptr) {
        const auto& jobs = _uploadQueue->getJobs();
        for (const auto& job : jobs) {
            if (!job.last_error.empty()) {
                lastError = job.last_error;
            }
        }
    }
    doc["last_error"] = lastError;

    serializeJson(doc, resp.body);
    return resp;
}

// =============================================================================
// Intervals.icu Credential Management Handlers (Native-Testable)
// =============================================================================

UploadRoutes::HttpResponse UploadRoutes::handleGetIntervalsStatus() const {
    HttpResponse resp;
    JsonDocument doc;

    bool configured    = (_intervalsUploader != nullptr) && _intervalsUploader->isConfigured();
    bool authenticated = (_intervalsUploader != nullptr) && _intervalsUploader->isAuthenticated();

    doc["configured"]    = configured;
    doc["authenticated"] = authenticated;
    doc["athlete_id"]    = (_intervalsUploader != nullptr) ? _intervalsUploader->getAthleteId() : "";
    doc["athlete_name"]  = (_intervalsUploader != nullptr) ? _intervalsUploader->getAthleteName() : "";
    doc["enabled"]       = (_intervalsUploader != nullptr) ? _intervalsUploader->isEnabled() : false;

    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleSaveIntervalsCredentials(const std::string& json_body) {
    HttpResponse resp;
    JsonDocument inDoc;
    DeserializationError err = deserializeJson(inDoc, json_body);
    if (err || !inDoc.is<JsonObject>()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Invalid JSON body";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    std::string athleteId = inDoc["athlete_id"] | "";
    std::string apiKey    = inDoc["api_key"] | "";

    if (athleteId.empty() || apiKey.empty()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "athlete_id and api_key are required";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (_intervalsUploader == nullptr) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "IntervalsIcuUploader not initialized";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (!_intervalsUploader->setApiCredentials(apiKey, athleteId)) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Failed to store Intervals.icu credentials";
        serializeJson(errDoc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_intervalsUploader);
    }
#endif

    JsonDocument outDoc;
    outDoc["ok"]         = true;
    outDoc["configured"] = _intervalsUploader->isConfigured();
    outDoc["athlete_id"] = _intervalsUploader->getAthleteId();
    serializeJson(outDoc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleTestIntervalsConnection() const {
    HttpResponse resp;
    JsonDocument doc;

    if (_intervalsUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "IntervalsIcuUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    bool success = _intervalsUploader->testConnection();
    doc["ok"]      = success;
    doc["message"] = success ? "Connection test passed" : "Connection test failed";
    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleIntervalsDisconnect() {
    HttpResponse resp;
    JsonDocument doc;

    if (_intervalsUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "IntervalsIcuUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    _intervalsUploader->disconnect();

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_intervalsUploader);
    }
#endif

    doc["ok"] = true;
    serializeJson(doc, resp.body);
    return resp;
}

// =============================================================================
// Wahoo Cloud OAuth2 & Credentials Handlers (Native-Testable)
// =============================================================================

UploadRoutes::HttpResponse UploadRoutes::handleGetWahooStatus(uint32_t now_epoch_s) const {
    HttpResponse resp;
    JsonDocument doc;

    bool configured    = (_wahooUploader != nullptr) && _wahooUploader->isConfigured();
    bool authenticated = (_wahooUploader != nullptr) && _wahooUploader->isAuthenticated();
    bool tokenValid    = (_wahooUploader != nullptr) && _wahooUploader->isTokenValid(now_epoch_s);

    doc["configured"]    = configured;
    doc["authenticated"] = authenticated;
    doc["connected"]     = authenticated;
    doc["token_valid"]   = tokenValid;
    doc["client_id"]     = (_wahooUploader != nullptr) ? _wahooUploader->getClientId() : "";
    doc["athlete_name"]  = (_wahooUploader != nullptr) ? _wahooUploader->getAthleteName() : "";
    doc["expires_at"]    = (_wahooUploader != nullptr) ? _wahooUploader->getTokenExpiresAt() : 0u;
    doc["enabled"]       = (_wahooUploader != nullptr) ? _wahooUploader->isEnabled() : true;

    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleSaveWahooCredentials(const std::string& body_json) {
    HttpResponse resp;
    JsonDocument inDoc;
    DeserializationError err = deserializeJson(inDoc, body_json);
    if (err || !inDoc.is<JsonObject>()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Invalid JSON body";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    std::string clientId     = inDoc["client_id"] | "";
    std::string clientSecret = inDoc["client_secret"] | "";

    if (clientId.empty() || clientSecret.empty()) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "client_id and client_secret are required";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (_wahooUploader == nullptr) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "WahooUploader not initialized";
        serializeJson(errDoc, resp.body);
        return resp;
    }

    if (!_wahooUploader->setClientCredentials(clientId, clientSecret)) {
        resp.status_code = 500;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "Failed to store Wahoo credentials";
        serializeJson(errDoc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_wahooUploader);
    }
#endif

    JsonDocument outDoc;
    outDoc["ok"]         = true;
    outDoc["configured"] = _wahooUploader->isConfigured();
    outDoc["client_id"]  = _wahooUploader->getClientId();
    serializeJson(outDoc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleGetWahooAuthUrl(const std::string& redirect_uri,
                                                               uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_wahooUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "WahooUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    std::string url = _wahooUploader->buildAuthorizeUrl(redirect_uri, now_ms);
    if (url.empty()) {
        resp.status_code = 400;
        doc["ok"] = false;
        doc["error"] = "Wahoo client_id not configured or invalid redirect_uri";
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]            = true;
    doc["url"]           = url;
    doc["authorize_url"] = url;
    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleWahooCallback(const std::string& code,
                                                             const std::string& state,
                                                             uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_wahooUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "WahooUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_wahooUploader->validateAndConsumeState(state, now_ms)) {
        resp.status_code = 403;
        doc["ok"] = false;
        doc["error"] = "Invalid or expired OAuth state";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (code.empty()) {
        resp.status_code = 400;
        doc["ok"] = false;
        doc["error"] = "Missing authorization code";
        serializeJson(doc, resp.body);
        return resp;
    }

    std::string errMsg;
    UploadStageResult res = _wahooUploader->exchangeAuthCode(code, 5000, errMsg);
    if (res != UploadStageResult::SUCCESS) {
        resp.status_code = 502;
        doc["ok"] = false;
        doc["error"] = errMsg.empty() ? "Token exchange failed" : errMsg;
        serializeJson(doc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_wahooUploader);
    }
#endif

    doc["ok"]            = true;
    doc["authenticated"] = _wahooUploader->isAuthenticated();
    doc["athlete_name"]  = _wahooUploader->getAthleteName();
    serializeJson(doc, resp.body);
    return resp;
}

UploadRoutes::HttpResponse UploadRoutes::handleWahooDisconnect() {
    HttpResponse resp;
    JsonDocument doc;

    if (_wahooUploader == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "WahooUploader not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    _wahooUploader->disconnect();

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        _configManager->saveModuleConfig(_wahooUploader);
    }
#endif

    doc["ok"]            = true;
    doc["authenticated"] = false;
    serializeJson(doc, resp.body);
    return resp;
}

// =============================================================================
// IWebContributor — Tab & Route Registration
// =============================================================================

void UploadRoutes::registerTabs(ITabRegistry& registry) {
    // Upload Services tab removed — content lives in Setup pill. Route
    // registrations in registerRoutes() remain functional.
    (void)registry;
}

void UploadRoutes::registerRoutes(PsychicHttpServer& server) {
#ifdef UNIT_TEST
    (void)server;
#else
    server.on("/upload_settings.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request,
                              response,
                              upload_settings_js_gz,
                              upload_settings_js_gz_len,
                              upload_settings_js_gz_etag,
                              "application/javascript");
    });

    auto checkAuth = [this](PsychicRequest* request, PsychicResponse* response) -> bool {
        if (_authManager != nullptr) {
            return _authManager->checkPortalAuth(request, response);
        }
        return true;
    };

    auto sendResp = [](PsychicResponse* response, const HttpResponse& r) -> esp_err_t {
        if (!r.content_disposition.empty()) {
            response->addHeader("Content-Disposition", r.content_disposition.c_str());
        }
        if (!r.content_encoding.empty()) {
            response->addHeader("Content-Encoding", r.content_encoding.c_str());
        }
        return response->send(r.status_code, r.content_type.c_str(), r.body.c_str());
    };

    server.on("/api/strava/status", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        std::time_t nowEpoch = std::time(nullptr);
        uint32_t epochS = (nowEpoch > 0) ? static_cast<uint32_t>(nowEpoch) : 0u;
        return sendResp(response, handleGetStravaStatus(epochS));
    });

    server.on("/api/strava/credentials", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        const char* body = request->bodyCStr();
        return sendResp(response, handleSaveStravaCredentials(body ? body : ""));
    });

    server.on("/api/strava/auth-url", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        std::string redirectUri;
        if (request->hasParam("redirect_uri")) {
            redirectUri = request->getParam("redirect_uri")->value().c_str();
        } else {
            std::string hostStr = request->host().c_str();
            if (hostStr.empty()) {
                hostStr = "echenon.local";
            }
            redirectUri = "http://" + hostStr + "/api/strava/callback";
        }
        return sendResp(response, handleGetStravaAuthUrl(redirectUri, millis()));
    });

    server.on("/api/strava/callback", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) {
        // No checkAuth — the OAuth state parameter is validated inside handleStravaCallback
        std::string code  = request->hasParam("code") ? request->getParam("code")->value().c_str() : "";
        std::string state = request->hasParam("state") ? request->getParam("state")->value().c_str() : "";
        HttpResponse result = handleStravaCallback(code, state, millis());

        if (result.status_code == 200) {
            return response->redirect("/#tab-strava");
        }
        // Extract error message from JSON body for the redirect query param
        std::string errMsg = "Authorization failed";
        JsonDocument errDoc;
        if (deserializeJson(errDoc, result.body) == DeserializationError::Ok && errDoc["error"].is<const char*>()) {
            errMsg = errDoc["error"].as<std::string>();
        }
        // URL-encode the error message (minimal: spaces and special chars)
        std::string encoded;
        for (char c : errMsg) {
            if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
                encoded += c;
            } else if (c == ' ') {
                encoded += '+';
            } else {
                char hex[4];
                snprintf(hex, sizeof(hex), "%%%02X", static_cast<unsigned char>(c));
                encoded += hex;
            }
        }
        std::string redirectUrl = "/#tab-strava?strava_error=" + encoded;
        return response->redirect(redirectUrl.c_str());
    });

    server.on("/api/strava/disconnect", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleStravaDisconnect());
    });

    // --- Multi-Sink Upload Status Routes ---

    server.on("/api/upload/sinks", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetUploadSinks());
    });

    server.on("/api/upload/status", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetUploadStatus());
    });

    // --- Intervals.icu Credential Routes ---

    server.on("/api/intervals/status", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetIntervalsStatus());
    });

    server.on("/api/intervals/credentials", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        const char* body = request->bodyCStr();
        return sendResp(response, handleSaveIntervalsCredentials(body ? body : ""));
    });

    server.on("/api/intervals/test", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleTestIntervalsConnection());
    });

    server.on("/api/intervals/disconnect", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleIntervalsDisconnect());
    });

    // --- Intervals.icu Settings JS Asset (PROGMEM) ---
    server.on("/intervals_settings.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request,
                              response,
                              intervals_settings_js_gz,
                              intervals_settings_js_gz_len,
                              intervals_settings_js_gz_etag,
                              "application/javascript");
    });

    // --- Wahoo Cloud Credential & OAuth2 Routes ---

    server.on("/api/wahoo/status", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetWahooStatus());
    });

    server.on("/api/wahoo/credentials", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        const char* body = request->bodyCStr();
        return sendResp(response, handleSaveWahooCredentials(body ? body : ""));
    });

    server.on("/api/wahoo/auth-url", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        std::string redirectUri;
        if (request->hasParam("redirect_uri")) {
            redirectUri = request->getParam("redirect_uri")->value().c_str();
        } else {
            std::string hostStr = request->host().c_str();
            if (hostStr.empty()) {
                hostStr = "echenon.local";
            }
            redirectUri = "http://" + hostStr + "/api/wahoo/callback";
        }
        return sendResp(response, handleGetWahooAuthUrl(redirectUri, millis()));
    });

    server.on("/api/wahoo/callback", HTTP_GET, [this](PsychicRequest* request, PsychicResponse* response) {
        // No checkAuth — the OAuth state parameter is validated inside handleWahooCallback
        std::string code  = request->hasParam("code") ? request->getParam("code")->value().c_str() : "";
        std::string state = request->hasParam("state") ? request->getParam("state")->value().c_str() : "";
        HttpResponse result = handleWahooCallback(code, state, millis());

        if (result.status_code == 200) {
            return response->redirect("/#tab-apps");
        }
        // Extract error message from JSON body for the redirect query param
        std::string errMsg = "Authorization failed";
        JsonDocument errDoc;
        if (deserializeJson(errDoc, result.body) == DeserializationError::Ok && errDoc["error"].is<const char*>()) {
            errMsg = errDoc["error"].as<std::string>();
        }
        // URL-encode the error message
        std::string encoded;
        for (char c : errMsg) {
            if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
                encoded += c;
            } else if (c == ' ') {
                encoded += '+';
            } else {
                char hex[4];
                snprintf(hex, sizeof(hex), "%%%02X", static_cast<unsigned char>(c));
                encoded += hex;
            }
        }
        std::string redirectUrl = "/#tab-apps?wahoo_error=" + encoded;
        return response->redirect(redirectUrl.c_str());
    });

    server.on("/api/wahoo/disconnect", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleWahooDisconnect());
    });

    // --- Wahoo Cloud Settings JS Asset (PROGMEM) ---
    server.on("/wahoo_settings.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request,
                              response,
                              wahoo_settings_js_gz,
                              wahoo_settings_js_gz_len,
                              wahoo_settings_js_gz_etag,
                              "application/javascript");
    });

#endif // UNIT_TEST
}

} // namespace echenon
