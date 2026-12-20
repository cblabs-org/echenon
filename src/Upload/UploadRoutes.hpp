#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/UploadRoutes.hpp
 * Description: Portal Web UI and REST API contributor (IWebContributor) for Strava, Intervals.icu, Wahoo OAuth/credentials, and upload queue status.
 */

#include <cstddef>
#include <cstdint>
#include <string>

#include "interfaces/IWebContributor.hpp"
#include "Upload/IntervalsIcuUploader.hpp"
#include "Upload/StravaUploader.hpp"
#include "Upload/UploadQueue.hpp"
#include "Upload/WahooUploader.hpp"

class AuthManager;
class ConfigManager;

namespace echenon {

/**
 * @brief Portal Web UI & REST API contributor for multi-sink upload status
 *        and Strava / Intervals.icu / Wahoo credential & OAuth2 management.
 */
class UploadRoutes : public IWebContributor {
public:
    /// HTTP response value type returned by native-testable handler methods.
    struct HttpResponse {
        int         status_code = 200;                 ///< HTTP status code
        std::string content_type = "application/json"; ///< MIME Content-Type header
        std::string content_disposition;               ///< Optional Content-Disposition attachment header
        std::string content_encoding;                  ///< Optional Content-Encoding header (e.g. "gzip")
        std::string body;                              ///< Serialized JSON response body
    };

    /// Default constructor.
    UploadRoutes() = default;

    /// Construct UploadRoutes wired to queue, uploaders, auth, and config services.
    explicit UploadRoutes(UploadQueue* uploadQueue,
                          StravaUploader* stravaUploader = nullptr,
                          IntervalsIcuUploader* intervalsUploader = nullptr,
                          WahooUploader* wahooUploader = nullptr,
                          AuthManager* authManager = nullptr,
                          ConfigManager* configManager = nullptr)
        : _uploadQueue(uploadQueue)
        , _stravaUploader(stravaUploader)
        , _intervalsUploader(intervalsUploader)
        , _wahooUploader(wahooUploader)
        , _authManager(authManager)
        , _configManager(configManager) {}

    /// Default destructor.
    ~UploadRoutes() override = default;

    // Dependency injection setters
    /// Attach UploadQueue dependency.
    void setUploadQueue(UploadQueue* uq) { _uploadQueue = uq; }
    /// Attach StravaUploader dependency.
    void setStravaUploader(StravaUploader* su) { _stravaUploader = su; }
    /// Attach IntervalsIcuUploader dependency.
    void setIntervalsUploader(IntervalsIcuUploader* iu) { _intervalsUploader = iu; }
    /// Attach WahooUploader dependency.
    void setWahooUploader(WahooUploader* wu) { _wahooUploader = wu; }
    /// Attach AuthManager dependency for portal auth enforcement.
    void setAuthManager(AuthManager* am) { _authManager = am; }
    /// Attach ConfigManager dependency for config persistence.
    void setConfigManager(ConfigManager* cm) { _configManager = cm; }

    // IWebContributor
    /// Register upload-service REST endpoints and settings JS assets.
    void registerRoutes(PsychicHttpServer& server) override;
    /// No-op tab registration (upload settings live in the Setup pill).
    void registerTabs(ITabRegistry& registry) override;

    // =========================================================================
    // Native-Testable Handler Methods
    // =========================================================================

    /// Handle GET /api/strava/status returning Strava OAuth configuration and queue counters.
    HttpResponse handleGetStravaStatus(uint32_t now_epoch_s = 0) const;
    /// Handle POST /api/strava/credentials saving BYOA client_id and client_secret.
    HttpResponse handleSaveStravaCredentials(const std::string& json_body);
    /// Handle GET /api/strava/auth-url returning Strava OAuth authorize URL with CSRF state nonce.
    HttpResponse handleGetStravaAuthUrl(const std::string& redirect_uri, uint32_t now_ms = 0);
    /// Handle GET /api/strava/callback validating CSRF nonce and exchanging auth code for tokens.
    HttpResponse handleStravaCallback(const std::string& code,
                                      const std::string& state,
                                      uint32_t now_ms = 0);
    /// Handle POST /api/strava/disconnect clearing Strava OAuth tokens.
    HttpResponse handleStravaDisconnect();

    // Multi-sink upload status endpoints
    /// Handle GET /api/upload/sinks returning configured upload sink descriptors.
    HttpResponse handleGetUploadSinks() const;
    /// Handle GET /api/upload/status returning overall upload queue jobs and status.
    HttpResponse handleGetUploadStatus() const;

    // Intervals.icu credential management endpoints
    /// Handle GET /api/intervals/status returning Intervals.icu configuration status.
    HttpResponse handleGetIntervalsStatus() const;
    /// Handle POST /api/intervals/credentials saving API key and athlete ID.
    HttpResponse handleSaveIntervalsCredentials(const std::string& json_body);
    /// Handle POST /api/intervals/test verifying Intervals.icu credential readiness.
    HttpResponse handleTestIntervalsConnection() const;
    /// Handle POST /api/intervals/disconnect clearing Intervals.icu credentials.
    HttpResponse handleIntervalsDisconnect();

    // Wahoo Cloud OAuth2 & credential management endpoints
    /// Handle GET /api/wahoo/status returning Wahoo OAuth configuration and token state.
    HttpResponse handleGetWahooStatus(uint32_t now_epoch_s = 0) const;
    /// Handle POST /api/wahoo/credentials saving BYOA client_id, client_secret, and redirect_uri.
    HttpResponse handleSaveWahooCredentials(const std::string& body_json);
    /// Handle GET /api/wahoo/auth-url returning Wahoo OAuth authorize URL with CSRF state nonce.
    HttpResponse handleGetWahooAuthUrl(const std::string& redirect_uri, uint32_t now_ms = 0);
    /// Handle GET /api/wahoo/callback validating CSRF nonce and exchanging auth code for tokens.
    HttpResponse handleWahooCallback(const std::string& code,
                                     const std::string& state,
                                     uint32_t now_ms = 0);
    /// Handle POST /api/wahoo/disconnect clearing Wahoo OAuth tokens.
    HttpResponse handleWahooDisconnect();

private:
    UploadQueue*          _uploadQueue       = nullptr;
    StravaUploader*       _stravaUploader    = nullptr;
    IntervalsIcuUploader* _intervalsUploader = nullptr;
    WahooUploader*        _wahooUploader     = nullptr;
    AuthManager*          _authManager       = nullptr;
    ConfigManager*        _configManager     = nullptr;
};

} // namespace echenon
