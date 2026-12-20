#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Session/SessionRoutes.hpp
 * Description: Portal Web UI and REST API contributor (IWebContributor) for session control, ride history, and TCX download.
 */

#include <cstddef>
#include <cstdint>
#include <string>

#include "interfaces/IWebContributor.hpp"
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
    /// HTTP response value type returned by native-testable handler methods.
    struct HttpResponse {
        int         status_code = 200;                 ///< HTTP status code
        std::string content_type = "application/json"; ///< MIME Content-Type header
        std::string content_disposition;               ///< Optional Content-Disposition attachment header
        std::string content_encoding;                  ///< Optional Content-Encoding header (e.g. "gzip")
        std::string body;                              ///< Serialized JSON or binary/TCX response body
    };

    /// Default constructor.
    SessionRoutes() = default;

    /// Construct SessionRoutes wired to session, store, queue, auth, and config services.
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

    /// Default destructor.
    ~SessionRoutes() override = default;

    // Dependency injection setters
    /// Attach SessionManager dependency.
    void setSessionManager(SessionManager* sm) { _sessionManager = sm; }
    /// Attach RideStore dependency.
    void setRideStore(RideStore* rs) { _rideStore = rs; }
    /// Attach UploadQueue dependency.
    void setUploadQueue(UploadQueue* uq) { _uploadQueue = uq; }
    /// Attach AuthManager dependency for portal auth enforcement.
    void setAuthManager(AuthManager* am) { _authManager = am; }
    /// Attach ConfigManager dependency for config persistence.
    void setConfigManager(ConfigManager* cm) { _configManager = cm; }

    // IWebContributor
    /// Register session lifecycle, history, download, and portal ride asset routes.
    void registerRoutes(PsychicHttpServer& server) override;
    /// No-op tab registration (session controls live on `/ride`).
    void registerTabs(ITabRegistry& registry) override;

    // =========================================================================
    // Native-Testable Handler Methods
    // =========================================================================

    /// Handle GET /api/session/status returning current session state, metrics, and config.
    HttpResponse handleGetStatus() const;
    /// Handle POST /api/session/start transitioning IDLE/ENDED -> ACTIVE.
    HttpResponse handleStart(uint32_t now_epoch_s = 0, uint32_t now_ms = 0);
    /// Handle POST /api/session/pause transitioning ACTIVE -> PAUSED.
    HttpResponse handlePause(uint32_t now_ms = 0);
    /// Handle POST /api/session/resume transitioning PAUSED -> ACTIVE.
    HttpResponse handleResume(uint32_t now_ms = 0);
    /// Handle POST /api/session/end finalizing active/paused session and queuing auto-upload.
    HttpResponse handleEnd(uint32_t now_ms = 0);
    /// Handle POST /api/session/discard deleting active or stored session by session_id.
    HttpResponse handleDiscard(uint32_t session_id = 0, uint32_t now_ms = 0);
    /// Handle POST /api/session/config updating auto-start, inactivity, and auto-upload settings.
    HttpResponse handleConfig(const std::string& json_body);
    /// Handle GET /api/session/history listing stored rides and per-sink upload sync states.
    HttpResponse handleGetHistory() const;
    /// Handle GET /api/session/download streaming `.tcx` or `.tcx.gz` for session_id.
    HttpResponse handleDownload(uint32_t session_id, bool gzip = false) const;
    /// Handle POST /api/session/upload enqueuing session_id across all enabled sinks.
    HttpResponse handleUpload(uint32_t session_id, uint32_t now_ms = 0);
    /// Handle POST /api/session/upload enqueuing session_id for a specific service_id sink.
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
