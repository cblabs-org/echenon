/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Session/SessionRoutes.cpp
 * Description: Implementation of session lifecycle, history, and TCX download REST endpoints and portal ride assets.
 *
 * Exported Functions/Classes:
 * - SessionRoutes: Implements session REST handlers and portal route registration
 *
 *   IWebContributor:
 *   - registerTabs():       No-op tab registration (controls live on `/ride`)
 *   - registerRoutes():     Register session REST endpoints and `/ride` assets
 *
 *   Own Public API:
 *   - handleGetStatus():    Return session state, live metrics, and configuration JSON
 *   - handleStart():        Start a new ride session
 *   - handlePause():        Pause the active ride session
 *   - handleResume():       Resume a paused ride session
 *   - handleEnd():          Finalize session and enqueue auto-upload if enabled
 *   - handleDiscard():      Discard active or stored session by session_id
 *   - handleConfig():       Update auto-start, inactivity, and auto-upload settings
 *   - handleGetHistory():   Return stored rides and per-sink upload sync states
 *   - handleDownload():     Stream `.tcx` or `.tcx.gz` download response
 *   - handleUpload():       Enqueue session upload across all or one sink
 */

#include "Session/SessionRoutes.hpp"
#include "AppFoundation.h"

#include <ArduinoJson.h>
#include <cstdlib>
#include <ctime>

#ifndef UNIT_TEST
#include <Arduino.h>
#include <PsychicHttp.h>
#include "AuthManager.hpp"
#include "ConfigManager.hpp"
#include "utils/serveGzipAsset.hpp"
#include "include/portal_assets/session_js.hpp"
#include "include/portal_assets/ride_html.hpp"
#include "include/portal_assets/ride_js.hpp"
#include "include/portal_assets/manifest_json.hpp"
#include "include/portal_assets/stored_rides_js.hpp"
#endif

namespace echenon {

// =============================================================================
// Session Lifecycle & History Handlers (Native-Testable)
// =============================================================================

SessionRoutes::HttpResponse SessionRoutes::handleGetStatus() const {
    HttpResponse resp;
    JsonDocument doc;

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    const RideStore* rs = resolveRideStore();
    uint16_t recCount = (rs != nullptr && rs->isSessionActive()) ? rs->getRecordCount() : 0;

    uint16_t avgW   = _sessionManager->getAvgPowerWatts();
    uint16_t maxW   = _sessionManager->getMaxPowerWatts();
    uint16_t workKj = _sessionManager->getTotalWorkKj();

    if (_sessionManager->getState() == SessionState::ENDED) {
        const RideSummary& last = _sessionManager->getLastSummary();
        recCount = last.record_count;
        avgW     = last.avg_power_w;
        maxW     = last.max_power_w;
        workKj   = last.total_work_kj;
    }

    doc["state"]                  = sessionStateToString(_sessionManager->getState());
    doc["session_id"]             = _sessionManager->getSessionId();
    doc["start_epoch_s"]          = _sessionManager->getStartEpochS();
    doc["elapsed_s"]              = _sessionManager->getElapsedSec();
    doc["record_count"]           = recCount;
    doc["avg_power_w"]            = avgW;
    doc["avg_watts"]              = avgW;
    doc["max_power_w"]            = maxW;
    doc["max_watts"]              = maxW;
    doc["total_work_kj"]          = workKj;
    doc["calories_kcal"]          = workKj;
    doc["auto_start_enabled"]     = _sessionManager->isAutoStartEnabled();
    doc["auto_start"]             = _sessionManager->isAutoStartEnabled();
    doc["auto_start_delay_sec"]   = _sessionManager->getAutoStartDelaySec();
    doc["inactivity_timeout_sec"] = _sessionManager->getInactivityTimeoutSec();
    doc["pause_timeout_s"]        = _sessionManager->getInactivityTimeoutSec();
    doc["auto_upload_enabled"]    = (_uploadQueue != nullptr) ? _uploadQueue->isAutoUploadEnabled() : true;

    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleStart(uint32_t now_epoch_s, uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_sessionManager->startSession(now_epoch_s, now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "Session cannot be started in current state";
        doc["state"] = sessionStateToString(_sessionManager->getState());
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["state"]      = sessionStateToString(_sessionManager->getState());
    doc["session_id"] = _sessionManager->getSessionId();
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handlePause(uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_sessionManager->pauseSession(now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "Session is not active";
        doc["state"] = sessionStateToString(_sessionManager->getState());
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["state"]      = sessionStateToString(_sessionManager->getState());
    doc["session_id"] = _sessionManager->getSessionId();
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleResume(uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_sessionManager->resumeSession(now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "Session is not paused";
        doc["state"] = sessionStateToString(_sessionManager->getState());
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["state"]      = sessionStateToString(_sessionManager->getState());
    doc["session_id"] = _sessionManager->getSessionId();
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleEnd(uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_sessionManager->endSession(now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "No active or paused session to end";
        doc["state"] = sessionStateToString(_sessionManager->getState());
        serializeJson(doc, resp.body);
        return resp;
    }

    const RideSummary& summary = _sessionManager->getLastSummary();

    if (_uploadQueue != nullptr && _uploadQueue->isAutoUploadEnabled() &&
        summary.session_id != 0 && _uploadQueue->findJob(summary.session_id) == nullptr) {
        _uploadQueue->enqueueSession(summary.session_id, now_ms);
    }

    doc["ok"]                = true;
    doc["state"]             = sessionStateToString(_sessionManager->getState());
    doc["session_id"]        = summary.session_id;
    doc["duration_s"]        = summary.duration_s;
    doc["active_duration_s"] = summary.active_duration_s;
    doc["record_count"]      = summary.record_count;
    doc["avg_power_w"]       = summary.avg_power_w;
    doc["max_power_w"]       = summary.max_power_w;
    doc["total_work_kj"]     = summary.total_work_kj;
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleDiscard(uint32_t session_id, uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    if (session_id != 0) {
        bool removed = false;
        if (_sessionManager != nullptr &&
            _sessionManager->getState() != SessionState::IDLE &&
            _sessionManager->getSessionId() == session_id) {
            removed = _sessionManager->discardSession(now_ms);
        }
        RideStore* rs = resolveRideStore();
        if (rs != nullptr && rs->discardSession(session_id)) {
            removed = true;
        }
        if (_uploadQueue != nullptr) {
            _uploadQueue->discardSession(session_id);
        }
        if (!removed) {
            resp.status_code = 404;
            doc["ok"] = false;
            doc["error"] = "Session not found";
            serializeJson(doc, resp.body);
            return resp;
        }
        doc["ok"]         = true;
        doc["session_id"] = session_id;
        serializeJson(doc, resp.body);
        return resp;
    }

    if (_sessionManager == nullptr) {
        resp.status_code = 500;
        doc["ok"] = false;
        doc["error"] = "SessionManager not initialized";
        serializeJson(doc, resp.body);
        return resp;
    }

    uint32_t activeId = _sessionManager->getSessionId();
    if (!_sessionManager->discardSession(now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "No active session to discard";
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["session_id"] = activeId;
    doc["state"]      = sessionStateToString(_sessionManager->getState());
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleConfig(const std::string& json_body) {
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

    bool anyField = false;

    if (_sessionManager != nullptr) {
        if (inDoc["auto_start_enabled"].is<bool>()) {
            _sessionManager->setAutoStartEnabled(inDoc["auto_start_enabled"].as<bool>());
            anyField = true;
        } else if (inDoc["auto_start"].is<bool>()) {
            _sessionManager->setAutoStartEnabled(inDoc["auto_start"].as<bool>());
            anyField = true;
        }

        if (inDoc["auto_start_delay_sec"].is<int>()) {
            int val = inDoc["auto_start_delay_sec"].as<int>();
            if (val <= 0 || val > 3600) {
                resp.status_code = 400;
                JsonDocument errDoc;
                errDoc["ok"] = false;
                errDoc["error"] = "auto_start_delay_sec out of range";
                serializeJson(errDoc, resp.body);
                return resp;
            }
            _sessionManager->setAutoStartDelaySec(static_cast<uint16_t>(val));
            anyField = true;
        }

        if (inDoc["inactivity_timeout_sec"].is<int>() || inDoc["pause_timeout_s"].is<int>()) {
            int val = inDoc["inactivity_timeout_sec"].is<int>()
                          ? inDoc["inactivity_timeout_sec"].as<int>()
                          : inDoc["pause_timeout_s"].as<int>();
            if (val <= 0 || val > 86400) {
                resp.status_code = 400;
                JsonDocument errDoc;
                errDoc["ok"] = false;
                errDoc["error"] = "inactivity_timeout_sec out of range";
                serializeJson(errDoc, resp.body);
                return resp;
            }
            _sessionManager->setInactivityTimeoutSec(static_cast<uint16_t>(val));
            anyField = true;
        }
    }

    if (_uploadQueue != nullptr) {
        if (inDoc["auto_upload_enabled"].is<bool>()) {
            _uploadQueue->setAutoUploadEnabled(inDoc["auto_upload_enabled"].as<bool>());
            anyField = true;
        } else if (inDoc["auto_upload"].is<bool>()) {
            _uploadQueue->setAutoUploadEnabled(inDoc["auto_upload"].as<bool>());
            anyField = true;
        }
    }

    if (!anyField) {
        resp.status_code = 400;
        JsonDocument errDoc;
        errDoc["ok"] = false;
        errDoc["error"] = "No recognized configuration fields provided";
        serializeJson(errDoc, resp.body);
        return resp;
    }

#ifndef UNIT_TEST
    if (_configManager != nullptr) {
        if (_sessionManager != nullptr) {
            _configManager->saveModuleConfig(_sessionManager);
        }
        if (_uploadQueue != nullptr) {
            _configManager->saveModuleConfig(_uploadQueue);
        }
    }
#endif

    JsonDocument outDoc;
    outDoc["ok"] = true;
    if (_sessionManager != nullptr) {
        outDoc["auto_start_enabled"]     = _sessionManager->isAutoStartEnabled();
        outDoc["auto_start"]             = _sessionManager->isAutoStartEnabled();
        outDoc["auto_start_delay_sec"]   = _sessionManager->getAutoStartDelaySec();
        outDoc["inactivity_timeout_sec"] = _sessionManager->getInactivityTimeoutSec();
        outDoc["pause_timeout_s"]        = _sessionManager->getInactivityTimeoutSec();
    }
    if (_uploadQueue != nullptr) {
        outDoc["auto_upload_enabled"] = _uploadQueue->isAutoUploadEnabled();
    }
    serializeJson(outDoc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleGetHistory() const {
    HttpResponse resp;
    JsonDocument doc;
    JsonArray ridesArr = doc["rides"].to<JsonArray>();

    const RideStore* rs = resolveRideStore();
    if (rs != nullptr) {
        const auto& rides = rs->getStoredRides();
        for (const auto& r : rides) {
            JsonObject obj = ridesArr.add<JsonObject>();
            obj["session_id"]        = r.session_id;
            obj["start_epoch_s"]     = r.start_epoch_s;
            obj["duration_s"]        = r.duration_s;
            obj["active_duration_s"] = r.active_duration_s;
            obj["record_count"]      = r.record_count;
            obj["avg_power_w"]       = r.avg_power_w;
            obj["max_power_w"]       = r.max_power_w;
            obj["avg_cadence_rpm"]   = r.avg_cadence_rpm;
            obj["avg_hr_bpm"]        = r.avg_hr_bpm;
            obj["max_hr_bpm"]        = r.max_hr_bpm;
            obj["total_work_kj"]     = r.total_work_kj;
            obj["ntp_valid"]         = r.ntp_valid;

            const char* uploadState = "NONE";
            if (_uploadQueue != nullptr) {
                const UploadJob* job = _uploadQueue->findJob(r.session_id);
                if (job != nullptr) {
                    if (job->stage == UploadStage::STAGE_COMPLETE) {
                        uploadState = "COMPLETE";
                    } else if (job->stage == UploadStage::STAGE_FAILED) {
                        uploadState = "FAILED";
                    } else {
                        uploadState = "PENDING";
                    }
                    obj["upload_stage"] = uploadStageToString(job->stage);
                    if (!job->remote_activity_id.empty()) {
                        obj["activity_id"] = job->remote_activity_id;
                    }
                }

                // Per-sink sync status array for multi-sink reporting
                JsonArray syncArr = obj["sync"].to<JsonArray>();
                for (size_t si = 0; si < _uploadQueue->getSinkCount(); ++si) {
                    IUploader* sink = _uploadQueue->getSink(si);
                    if (sink == nullptr) continue;
                    const UploadJob* sinkJob = _uploadQueue->findJob(r.session_id, sink->serviceId());
                    JsonObject syncObj = syncArr.add<JsonObject>();
                    syncObj["service_id"] = sink->serviceId();
                    if (sinkJob != nullptr) {
                        if (sinkJob->stage == UploadStage::STAGE_COMPLETE) {
                            syncObj["status"] = "COMPLETE";
                        } else if (sinkJob->stage == UploadStage::STAGE_FAILED) {
                            syncObj["status"] = "FAILED";
                        } else {
                            syncObj["status"] = "PENDING";
                        }
                        syncObj["remote_id"] = sinkJob->remote_activity_id;
                        syncObj["remote_url"] = "";  // URL construction is sink-specific
                        syncObj["error"] = sinkJob->last_error;
                    } else {
                        syncObj["status"] = "NONE";
                        syncObj["remote_id"] = "";
                        syncObj["remote_url"] = "";
                        syncObj["error"] = "";
                    }
                }
            }
            obj["upload_state"] = uploadState;
        }
    }

    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleDownload(uint32_t session_id, bool gzip) const {
    HttpResponse resp;
    const RideStore* rs = resolveRideStore();
    if (rs == nullptr || session_id == 0 || rs->findStoredRide(session_id) == nullptr) {
        resp.status_code = 404;
        resp.body = "{\"ok\":false,\"error\":\"Ride session not found\"}";
        return resp;
    }

    std::string streamBuf;
    auto writeChunk = [&streamBuf](const uint8_t* data, size_t len) -> bool {
        if (data != nullptr && len > 0) {
            streamBuf.append(reinterpret_cast<const char*>(data), len);
        }
        return true;
    };

    bool ok = gzip ? TCXGenerator::generateTcxGzFromStore(*rs, session_id, writeChunk)
                   : TCXGenerator::generateTcxFromStore(*rs, session_id, writeChunk);
    if (!ok) {
        resp.status_code = 500;
        resp.body = "{\"ok\":false,\"error\":\"Failed to generate TCX stream\"}";
        return resp;
    }

    resp.status_code = 200;
    resp.content_type = gzip ? "application/gzip" : "application/vnd.garmin.tcx+xml";
    resp.content_disposition = "attachment; filename=\"echenon_" + std::to_string(session_id) +
                               (gzip ? ".tcx.gz\"" : ".tcx\"");
    if (gzip) {
        resp.content_encoding = "gzip";
    }
    resp.body = std::move(streamBuf);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleUpload(uint32_t session_id, uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    const RideStore* rs = resolveRideStore();
    if (rs == nullptr || session_id == 0 || rs->findStoredRide(session_id) == nullptr) {
        resp.status_code = 404;
        doc["ok"] = false;
        doc["error"] = "Ride session not found";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (_uploadQueue == nullptr) {
        resp.status_code = 503;
        doc["ok"] = false;
        doc["error"] = "Upload queue not available";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (!_uploadQueue->enqueueSession(session_id, now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "Failed to enqueue session for upload";
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["session_id"] = session_id;
    doc["state"]      = "PENDING";
    serializeJson(doc, resp.body);
    return resp;
}

SessionRoutes::HttpResponse SessionRoutes::handleUpload(uint32_t session_id, const std::string& service_id, uint32_t now_ms) {
    HttpResponse resp;
    JsonDocument doc;

    // If no service_id, fall back to all-sinks enqueue
    if (service_id.empty()) {
        return handleUpload(session_id, now_ms);
    }

    const RideStore* rs = resolveRideStore();
    if (rs == nullptr || session_id == 0 || rs->findStoredRide(session_id) == nullptr) {
        resp.status_code = 404;
        doc["ok"] = false;
        doc["error"] = "Ride session not found";
        serializeJson(doc, resp.body);
        return resp;
    }

    if (_uploadQueue == nullptr) {
        resp.status_code = 503;
        doc["ok"] = false;
        doc["error"] = "Upload queue not available";
        serializeJson(doc, resp.body);
        return resp;
    }

    // Verify the requested sink exists
    IUploader* sink = _uploadQueue->findSinkById(service_id.c_str());
    if (sink == nullptr) {
        resp.status_code = 404;
        doc["ok"] = false;
        doc["error"] = "Unknown service_id";
        serializeJson(doc, resp.body);
        return resp;
    }

    // Remove any existing job for this (session_id, service_id) and re-enqueue
    // For now, enqueue all sinks — the job will be created for any missing sinks
    if (!_uploadQueue->enqueueSession(session_id, now_ms)) {
        resp.status_code = 409;
        doc["ok"] = false;
        doc["error"] = "Failed to enqueue session for upload";
        serializeJson(doc, resp.body);
        return resp;
    }

    doc["ok"]         = true;
    doc["session_id"] = session_id;
    doc["service_id"] = service_id;
    doc["state"]      = "PENDING";
    serializeJson(doc, resp.body);
    return resp;
}

// =============================================================================
// IWebContributor — Tab & Route Registration
// =============================================================================

void SessionRoutes::registerTabs(ITabRegistry& registry) {
    // Session tab removed — content lives on /ride page. Route registrations in
    // registerRoutes() remain functional.
    (void)registry;
}

void SessionRoutes::registerRoutes(PsychicHttpServer& server) {
#ifdef UNIT_TEST
    (void)server;
#else
    // Serve gzipped portal tab JavaScript assets
    server.on("/session.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request,
                              response,
                              session_js_gz,
                              session_js_gz_len,
                              session_js_gz_etag,
                              "application/javascript");
    });

    // Standalone /ride page assets
    server.on("/ride", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response, ride_html_gz, ride_html_gz_len, ride_html_gz_etag, "text/html");
    });
    server.on("/ride.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response, ride_js_gz, ride_js_gz_len, ride_js_gz_etag, "application/javascript");
    });
    server.on("/manifest.json", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response, manifest_json_gz, manifest_json_gz_len, manifest_json_gz_etag, "application/manifest+json");
    });

    // Serve Stored Rides pill JavaScript
    server.on("/stored_rides.js", HTTP_GET, [](PsychicRequest* request, PsychicResponse* response) {
        return serveGzipAsset(request, response,
                              stored_rides_js_gz,
                              stored_rides_js_gz_len,
                              stored_rides_js_gz_etag,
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

    auto extractSessionId = [](PsychicRequest* request) -> uint32_t {
        if (request->hasParam("id")) {
            return static_cast<uint32_t>(std::strtoul(request->getParam("id")->value().c_str(), nullptr, 10));
        }
        const char* body = request->bodyCStr();
        if (body != nullptr && body[0] != '\0') {
            JsonDocument doc;
            if (!deserializeJson(doc, body) && doc.is<JsonObject>()) {
                if (doc["id"].is<uint32_t>()) {
                    return doc["id"].as<uint32_t>();
                }
                if (doc["session_id"].is<uint32_t>()) {
                    return doc["session_id"].as<uint32_t>();
                }
            }
        }
        return 0;
    };

    server.on("/api/session/status", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetStatus());
    });

    server.on("/api/session/start", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        std::time_t nowEpoch = std::time(nullptr);
        uint32_t epochS = (nowEpoch > 0) ? static_cast<uint32_t>(nowEpoch) : 0u;
        return sendResp(response, handleStart(epochS, millis()));
    });

    server.on("/api/session/pause", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handlePause(millis()));
    });

    server.on("/api/session/resume", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleResume(millis()));
    });

    server.on("/api/session/end", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleEnd(millis()));
    });

    server.on("/api/session/stop", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleEnd(millis()));
    });

    server.on("/api/session/discard", HTTP_POST, [this, checkAuth, sendResp, extractSessionId](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        uint32_t sid = extractSessionId(request);
        return sendResp(response, handleDiscard(sid, millis()));
    });

    server.on("/api/session/config", HTTP_POST, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        const char* body = request->bodyCStr();
        return sendResp(response, handleConfig(body ? body : ""));
    });

    server.on("/api/session/history", HTTP_GET, [this, checkAuth, sendResp](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        return sendResp(response, handleGetHistory());
    });

    server.on("/api/session/download", HTTP_GET, [this, checkAuth](PsychicRequest* request, PsychicResponse* response) -> esp_err_t {
        if (!checkAuth(request, response)) return ESP_OK;
        uint32_t sid = request->hasParam("id")
                           ? static_cast<uint32_t>(std::strtoul(request->getParam("id")->value().c_str(), nullptr, 10))
                           : 0u;
        bool gzip = false;
        if (request->hasParam("format")) {
            std::string fmtVal = request->getParam("format")->value().c_str();
            gzip = (fmtVal == "tcx.gz" || fmtVal == "gz");
        }
        if (!gzip && request->hasParam("gz")) {
            std::string gzVal = request->getParam("gz")->value().c_str();
            gzip = (gzVal == "1" || gzVal == "true");
        }

        const RideStore* rs = resolveRideStore();
        if (rs == nullptr || sid == 0 || rs->findStoredRide(sid) == nullptr) {
            return response->send(404, "application/json", "{\"ok\":false,\"error\":\"Ride session not found\"}");
        }

        response->setContentType(gzip ? "application/gzip" : "application/vnd.garmin.tcx+xml");
        std::string disp = "attachment; filename=\"echenon_" + std::to_string(sid) +
                           (gzip ? ".tcx.gz\"" : ".tcx\"");
        response->addHeader("Content-Disposition", disp.c_str());

        auto writeChunk = [response](const uint8_t* data, size_t len) -> bool {
            if (data == nullptr || len == 0) {
                return true;
            }
            return response->sendChunk(const_cast<uint8_t*>(data), len) == ESP_OK;
        };

        bool ok = gzip ? TCXGenerator::generateTcxGzFromStore(*rs, sid, writeChunk)
                       : TCXGenerator::generateTcxFromStore(*rs, sid, writeChunk);
        if (!ok) {
            return ESP_FAIL;
        }
        return response->finishChunking();
    });

    server.on("/api/session/upload", HTTP_POST, [this, checkAuth, sendResp, extractSessionId](PsychicRequest* request, PsychicResponse* response) {
        if (!checkAuth(request, response)) return ESP_OK;
        uint32_t sid = extractSessionId(request);
        // Extract optional service_id for single-sink retry
        std::string serviceId;
        const char* body = request->bodyCStr();
        if (body != nullptr && body[0] != '\0') {
            JsonDocument bdoc;
            if (!deserializeJson(bdoc, body) && bdoc.is<JsonObject>()) {
                if (bdoc["service_id"].is<const char*>()) {
                    serviceId = bdoc["service_id"].as<std::string>();
                }
            }
        }
        if (!serviceId.empty()) {
            return sendResp(response, handleUpload(sid, serviceId, millis()));
        }
        return sendResp(response, handleUpload(sid, millis()));
    });

#endif // UNIT_TEST
}

} // namespace echenon
