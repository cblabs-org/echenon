#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Session/SessionRoutes.hpp
 * Description: Portal Web UI and REST API contributor (IWebContributor) for session control, ride history, and TCX download.
 *
 * Exported Functions/Classes:
 * - SessionRoutes: Portal Web UI & REST API contributor for ride sessions and TCX downloads
 *   - HttpResponse:         Native-testable HTTP response value struct
 *
 *   IWebContributor:
 *   - registerRoutes():     Register session lifecycle, history, download, and `/ride` asset routes
 *   - registerTabs():       No-op tab registration (controls live on `/ride`)
 *
 *   Own Public API:
 *   - setSessionManager():  Attach SessionManager dependency
 *   - setRideStore():       Attach RideStore dependency
 *   - setUploadQueue():     Attach UploadQueue dependency
 *   - setAuthManager():     Attach AuthManager dependency
 *   - setConfigManager():   Attach ConfigManager dependency
 *   - handleGetStatus():    Handle GET /api/session/status
 *   - handleStart():        Handle POST /api/session/start
 *   - handlePause():        Handle POST /api/session/pause
 *   - handleResume():       Handle POST /api/session/resume
 *   - handleEnd():          Handle POST /api/session/end
 *   - handleDiscard():      Handle POST /api/session/discard
 *   - handleConfig():       Handle POST /api/session/config
 *   - handleGetHistory():   Handle GET /api/session/history
 *   - handleDownload():     Handle GET /api/session/download
 *   - handleUpload():       Handle POST /api/session/upload
 */

#include <cstddef>
#include <cstdint>
#include <string>

#include "AppFoundation.h"
#include "RideExport/RideStore.hpp"
#include "RideExport/TCXGenerator.hpp"
#include "Session/SessionManager.hpp"
#include "Upload/UploadQueue.hpp"

class AuthManager;
class ConfigManager;

namespace echenon {

/**
 * @brief Portal Web UI & REST API contributor for Ride Session Management,
 *        standalone `/ride` page assets, and TCX/TCX.gz ride downloads.
 */
class SessionRoutes : public IWebContributor {
public:
    /** @brief HTTP response value type returned by native-testable handler methods. */
    struct HttpResponse {
        int         status_code = 200;                 ///< HTTP status code
        std::string content_type = "application/json"; ///< MIME Content-Type header
        std::string content_disposition;               ///< Optional Content-Disposition attachment header
        std::string content_encoding;                  ///< Optional Content-Encoding header (e.g. "gzip")
        std::string body;                              ///< Serialized JSON or binary/TCX response body
    };

    /** @brief Default constructor. */
    SessionRoutes() = default;

    /** @brief Construct SessionRoutes wired to session, store, queue, auth, and config services. */
    explicit SessionRoutes(SessionManager* sessionManager,
                           RideStore* rideStore = nullptr,
                           UploadQueue* uploadQueue = nullptr,
                           AuthManager* authManager = nullptr,
                           ConfigManager* configManager = nullptr)
        : _sessionManager(sessionManager)
        , _rideStore(rideStore)
        , _uploadQueue(uploadQueue)
        , _authManager(authManager)
        , _configManager(configManager) {}

    /** @brief Default destructor. */
    ~SessionRoutes() override = default;

    // Dependency injection setters
    /** @brief Attach SessionManager dependency. */
    void setSessionManager(SessionManager* sm) { _sessionManager = sm; }
    /** @brief Attach RideStore dependency. */
    void setRideStore(RideStore* rs) { _rideStore = rs; }
    /** @brief Attach UploadQueue dependency. */
    void setUploadQueue(UploadQueue* uq) { _uploadQueue = uq; }
    /** @brief Attach AuthManager dependency for portal auth enforcement. */
    void setAuthManager(AuthManager* am) { _authManager = am; }
    /** @brief Attach ConfigManager dependency for config persistence. */
    void setConfigManager(ConfigManager* cm) { _configManager = cm; }

    // IWebContributor
    /** @brief Register session lifecycle, history, download, and portal ride asset routes. */
    void registerRoutes(PsychicHttpServer& server) override;
    /** @brief No-op tab registration (session controls live on `/ride`). */
    void registerTabs(ITabRegistry& registry) override;

    // =========================================================================
    // Native-Testable Handler Methods
    // =========================================================================

    /** @brief Handle GET /api/session/status returning current session state, metrics, and config. */
    HttpResponse handleGetStatus() const;
    /** @brief Handle POST /api/session/start transitioning IDLE/ENDED -> ACTIVE. */
    HttpResponse handleStart(uint32_t now_epoch_s = 0, uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/pause transitioning ACTIVE -> PAUSED. */
    HttpResponse handlePause(uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/resume transitioning PAUSED -> ACTIVE. */
    HttpResponse handleResume(uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/end finalizing active/paused session and queuing auto-upload. */
    HttpResponse handleEnd(uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/discard deleting active or stored session by session_id. */
    HttpResponse handleDiscard(uint32_t session_id = 0, uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/config updating auto-start, inactivity, and auto-upload settings. */
    HttpResponse handleConfig(const std::string& json_body);
    /** @brief Handle GET /api/session/history listing stored rides and per-sink upload sync states. */
    HttpResponse handleGetHistory() const;
    /** @brief Handle GET /api/session/download streaming `.tcx` or `.tcx.gz` for session_id. */
    HttpResponse handleDownload(uint32_t session_id, bool gzip = false) const;
    /** @brief Handle POST /api/session/upload enqueuing session_id across all enabled sinks. */
    HttpResponse handleUpload(uint32_t session_id, uint32_t now_ms = 0);
    /** @brief Handle POST /api/session/upload enqueuing session_id for a specific service_id sink. */
    HttpResponse handleUpload(uint32_t session_id, const std::string& service_id, uint32_t now_ms = 0);

private:
    RideStore* resolveRideStore() const {
        if (_rideStore != nullptr) {
            return _rideStore;
        }
        if (_sessionManager != nullptr) {
            return &_sessionManager->getRideStore();
        }
        return nullptr;
    }

    SessionManager* _sessionManager = nullptr;
    RideStore*      _rideStore      = nullptr;
    UploadQueue*    _uploadQueue    = nullptr;
    AuthManager*    _authManager    = nullptr;
    ConfigManager*  _configManager  = nullptr;
};

} // namespace echenon
