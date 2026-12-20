#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/WahooUploader.hpp
 * Description: Wahoo Cloud API uploader implementing IUploader and IConfigurable ("echenon_wahoo") with BYOA OAuth 2.0, CSRF nonce, KeyManager secrets, and Redactor integration (SPEC.md §10.2–§10.5).
 *
 * Exported Functions/Classes:
 * - WahooUploader: Wahoo Cloud API uploader with BYOA OAuth 2.0 and synchronous multipart uploads
 *
 *   Lifecycle & DI:
 *   - WahooUploader():        Construct uploader with default or injected dependencies
 *   - begin() / loadCredentials(): Load persisted secrets and register with Redactor
 *   - setSecretStore() / getSecretStore(): Inject or inspect ISecretStore
 *   - setKeyManager() / getKeyManager():   Attach or inspect KeyManager
 *   - setHttpClient() / getHttpClient():   Inject or inspect IHttpClient
 *   - setFileSystem() / getFileSystem():   Attach or inspect IRideFileSystem
 *   - setSecretRegistrar() / setMetadataSaveCallback() / setRandomGenerator(): Callback hooks
 *   - defaultRegisterSecret(): Default Redactor secret registrar
 *
 *   IUploader:
 *   - serviceId():            Return canonical sink ID ("wahoo")
 *   - name() / serviceName(): Return display name ("Wahoo Cloud")
 *   - isEnabled():            Return true if auto-upload sink is enabled
 *   - isConfigured():         Return true when enabled with client_id and client_secret
 *   - isAuthenticated():      Return true when OAuth refresh_token is present
 *   - needsTokenRefresh():    Return true if access_token is empty or near expiry
 *   - refreshToken():         Refresh OAuth access token and persist rotated refresh token
 *   - postUpload():           POST multipart `.tcx.gz` workout to Wahoo `/v1/workouts`
 *   - pollUploadStatus():     Confirm upload synchronously (SUCCESS)
 *   - setTransportContext():  Forward TLS client pointer to IHttpClient
 *
 *   IConfigurable:
 *   - getConfigNamespace():   Return namespace ("echenon_wahoo")
 *   - getSchemaVersion() / getConfigSchemaVersion(): Return schema version (1)
 *   - applyConfig():          Apply persisted non-secret metadata
 *   - serializeConfig() / buildConfig(): Serialize non-secret metadata into JSON
 *   - resetConfig():          Reset non-secret metadata to defaults
 *
 *   Own Public API:
 *   - setClientCredentials() / saveCredentials(): Persist BYOA client credentials
 *   - buildAuthorizeUrl() / validateAndConsumeState() / exchangeAuthCode(): OAuth 2.0 flow
 *   - disconnect() / clearCredentials(): Remove tokens or all credentials
 *   - getClientId() / setClientId() / getAthleteName() / setAthleteName() / getUserName() / setUserName(): Metadata accessors
 *   - getTokenExpiresAt() / setTokenExpiresAt() / getExpiresAt() / setExpiresAt() / isTokenValid(): Token expiry helpers
 *   - setEnabled() / getPendingState() / isStateActive() / getRedirectUri() / setRedirectUri(): Control and OAuth accessors
 *   - getAccessToken() / getRefreshToken() / getClientSecret(): Cached credential accessors
 *   - getRedactorWarningCount() / isRedactorSaturated() / getLastRedactorWarning(): Redactor telemetry
 *   - buildMultipartRequest() / assembleMultipartBody() / urlEncode(): Request helpers
 */

#include "UploadCore/IUploader.hpp"
#include "UploadCore/UploadTransport.hpp"
#include "RideExport/RideStore.hpp"
#include "AppFoundation.h"
#include "lib/Redactor/Redactor.h"
#if defined(ESP_PLATFORM)
#include "Upload/EspUploaderHttpClient.hpp"
#include "Upload/KeyManagerSecretStore.hpp"
#endif

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class KeyManager;

namespace echenon {

// =============================================================================
// WahooUploader (SPEC.md §10.2–§10.5)
// =============================================================================

/**
 * @brief Wahoo Cloud API uploader supporting BYOA OAuth 2.0 token rotation,
 *        CSRF state nonces, and synchronous multipart `.tcx.gz` workout uploads.
 */
class WahooUploader : public IUploader, public IConfigurable {
public:
    // --- Constants ---
    static constexpr const char* AUTHORIZE_URL = "https://api.wahooligan.com/oauth/authorize"; ///< Wahoo OAuth authorize URL
    static constexpr const char* TOKEN_URL     = "https://api.wahooligan.com/oauth/token";     ///< Wahoo OAuth token exchange/refresh URL
    static constexpr const char* WORKOUTS_URL  = "https://api.wahooligan.com/v1/workouts";     ///< Wahoo Cloud workout upload endpoint

    static constexpr const char* KEY_CLIENT_SECRET = "wahoo.client_secret"; ///< ISecretStore key for OAuth client_secret
    static constexpr const char* KEY_REFRESH_TOKEN = "wahoo.refresh_token"; ///< ISecretStore key for OAuth refresh_token
    static constexpr const char* KEY_ACCESS_TOKEN  = "wahoo.access_token";  ///< ISecretStore key for OAuth access_token

    static constexpr uint32_t STATE_TTL_MS          = 600000u; ///< 10-minute single-use nonce TTL
    static constexpr size_t   STATE_HEX_LEN         = 32u;     ///< 128-bit hex nonce length
    static constexpr uint32_t TOKEN_EXPIRY_MARGIN_S = 60u;     ///< Refresh 60 s before expiry

    /** @brief Callback invoked to register a secret with the Redactor; returns true if protected. */
    using SecretRegistrarFn = bool(*)(const std::string& secret, void* ctx);

    /** @brief Optional callback invoked when non-secret token metadata (expires_at, athlete_name) changes. */
    using MetadataSaveFn = bool(*)(uint32_t expires_at, const std::string& athlete_name, void* ctx);

    /** @brief Optional injectable 32-bit random word generator for state nonces. */
    using RandomU32Fn = uint32_t(*)(void* ctx);

    /** @brief Default constructor using in-memory secret store and default Redactor registrar. */
    WahooUploader();
    /** @brief Construct WahooUploader with injectable secret store, HTTP client, and Redactor registrar. */
    explicit WahooUploader(ISecretStore* secretStore,
                           IHttpClient* httpClient = nullptr,
                           SecretRegistrarFn secretRegistrar = nullptr,
                           void* secretRegistrarCtx = nullptr);
    /** @brief Default destructor. */
    ~WahooUploader() override = default;

    // --- Dependency Injection & Initialization ---
    /** @brief Load persisted Wahoo secrets from ISecretStore and register them with Redactor. */
    bool begin();
    /** @brief Reload client_secret, refresh_token, and access_token from ISecretStore. */
    bool loadCredentials();

    /** @brief Override backing ISecretStore (falls back to internal InMemorySecretStore if nullptr). */
    void setSecretStore(ISecretStore* store);
    /** @brief Return active ISecretStore pointer. */
    ISecretStore* getSecretStore() const { return _secretStore; }

    /** @brief Attach framework KeyManager and switch secret storage to KeyManagerSecretStore on ESP32. */
    void setKeyManager(KeyManager* keyManager);
    /** @brief Return attached KeyManager pointer. */
    KeyManager* getKeyManager() const { return _keyManager; }

    /** @brief Inject custom IHttpClient transport (used for native unit tests). */
    void setHttpClient(IHttpClient* httpClient);
    /** @brief Return active IHttpClient pointer. */
    IHttpClient* getHttpClient() const { return _httpClient; }

    /** @brief Attach IRideFileSystem for reading `.tcx.gz` upload payloads. */
    void setFileSystem(IRideFileSystem* fs) { _fs = fs; }
    /** @brief Return attached IRideFileSystem pointer. */
    IRideFileSystem* getFileSystem() const { return _fs; }

    /** @brief Override Redactor secret registration callback (bound once at boot). */
    void setSecretRegistrar(SecretRegistrarFn fn, void* ctx = nullptr);
    /** @brief Register callback invoked to persist updated OAuth token metadata (bound once at boot). */
    void setMetadataSaveCallback(MetadataSaveFn fn, void* ctx = nullptr) {
        _metadataSaveFn  = fn;
        _metadataSaveCtx = fn ? ctx : nullptr;
    }
    /** @brief Override random word generator used for OAuth CSRF state nonces. */
    void setRandomGenerator(RandomU32Fn fn, void* ctx = nullptr) {
        _randomU32Fn  = fn;
        _randomU32Ctx = fn ? ctx : nullptr;
    }

    /** @brief Default Redactor registration helper wrapping Redactor::instance().registerSecret(). */
    static bool defaultRegisterSecret(const std::string& secret, void* ctx = nullptr);

    // --- BYOA Credentials & OAuth 2.0 Flow ---

    /** @brief Save BYOA Client ID & Client Secret (persists secret via ISecretStore and registers with Redactor). */
    bool setClientCredentials(const std::string& client_id, const std::string& client_secret);
    /** @brief Alias for setClientCredentials(). */
    bool saveCredentials(const std::string& client_id, const std::string& client_secret) {
        return setClientCredentials(client_id, client_secret);
    }

    /** @brief Generate single-use 32-hex state nonce (10 min TTL) and return Wahoo OAuth authorize URL. */
    std::string buildAuthorizeUrl(const std::string& redirect_uri, uint32_t now_ms = 0);

    /** @brief Validate and immediately consume the active OAuth state nonce (single-use, 10 min TTL). */
    bool validateAndConsumeState(const std::string& state, uint32_t now_ms = 0);

    /** @brief Exchange an OAuth authorization code for access_token & refresh_token. */
    UploadStageResult exchangeAuthCode(
        const std::string& code,
        uint32_t timeout_ms,
        std::string& err_msg);

    /** @brief Exchange an OAuth authorization code with explicit redirect_uri for access_token & refresh_token. */
    UploadStageResult exchangeAuthCode(
        const std::string& code,
        const std::string& redirect_uri,
        uint32_t timeout_ms,
        std::string& err_msg);

    /** @brief Execute the OAuth token refresh stage within timeout_ms. */
    UploadStageResult refreshToken(uint32_t timeout_ms, std::string& err_msg) override;

    /** @brief Disconnect Wahoo account (deletes access_token & refresh_token from ISecretStore). */
    bool disconnect();

    /** @brief Clear all Wahoo credentials including client_id & client_secret. */
    bool clearCredentials();

    // --- Accessors ---
    /** @brief Return configured BYOA Wahoo client_id. */
    const std::string& getClientId() const { return _clientId; }
    /** @brief Set BYOA Wahoo client_id. */
    void setClientId(const std::string& client_id) { _clientId = client_id; }

    /** @brief Return authenticated Wahoo athlete/user display name. */
    const std::string& getAthleteName() const { return _athleteName; }
    /** @brief Set Wahoo athlete/user display name. */
    void setAthleteName(const std::string& name) { _athleteName = name; }

    /** @brief Alias for getAthleteName(). */
    const std::string& getUserName() const { return _athleteName; }
    /** @brief Alias for setAthleteName(). */
    void setUserName(const std::string& name) { _athleteName = name; }

    /** @brief Return OAuth access_token expiration Unix epoch (seconds). */
    uint32_t getTokenExpiresAt() const { return _tokenExpiresAt; }
    /** @brief Set OAuth access_token expiration Unix epoch (seconds). */
    void setTokenExpiresAt(uint32_t expires_at) { _tokenExpiresAt = expires_at; }
    /** @brief Alias for getTokenExpiresAt(). */
    uint32_t getExpiresAt() const { return _tokenExpiresAt; }
    /** @brief Alias for setTokenExpiresAt(). */
    void setExpiresAt(uint32_t expires_at) { _tokenExpiresAt = expires_at; }

    /** @brief Return true if Wahoo auto-upload sink is enabled. */
    bool isEnabled() const override { return _enabled; }
    /** @brief Enable or disable the Wahoo upload sink. */
    void setEnabled(bool enabled) { _enabled = enabled; }

    /** @brief Return currently active OAuth CSRF state nonce (for unit tests). */
    const std::string& getPendingState() const { return _pendingState; }
    /** @brief Return true if an OAuth CSRF state nonce is currently active. */
    bool isStateActive() const { return _stateActive; }

    /** @brief Return cached OAuth access_token. */
    const std::string& getAccessToken() const { return _accessToken; }
    /** @brief Return cached OAuth refresh_token. */
    const std::string& getRefreshToken() const { return _refreshToken; }
    /** @brief Return cached BYOA client_secret. */
    const std::string& getClientSecret() const { return _clientSecret; }

    /** @brief Return configured OAuth redirect_uri. */
    const std::string& getRedirectUri() const { return _redirectUri; }
    /** @brief Set OAuth redirect_uri. */
    void setRedirectUri(const std::string& uri) { _redirectUri = uri; }

    /** @brief Return true if authenticated and access_token is not within TOKEN_EXPIRY_MARGIN_S of expiry. */
    bool isTokenValid(uint32_t now_epoch_s) const {
        return isAuthenticated() && !needsTokenRefresh(now_epoch_s);
    }

    /** @brief Return count of Redactor registration warnings encountered. */
    uint32_t getRedactorWarningCount() const { return _redactorWarningCount; }
    /** @brief Return true if Redactor secret slot table reached saturation. */
    bool isRedactorSaturated() const { return _redactorSaturated; }
    /** @brief Return most recent Redactor warning message. */
    const std::string& getLastRedactorWarning() const { return _lastRedactorWarning; }

    // --- Multipart Request Builder Helpers ---
    /** @brief Build multipart/form-data request headers, preamble, and payload for Wahoo `/v1/workouts`. */
    static void buildMultipartRequest(
        uint32_t session_id,
        const std::string& tcx_gz_path,
        const std::string& bearer_token,
        const uint8_t* file_data,
        size_t file_len,
        MultipartUploadRequest& out_req);

    /** @brief Concatenate multipart header, binary `.tcx.gz` bytes, and closing boundary into a request body. */
    static std::string assembleMultipartBody(const MultipartUploadRequest& req);
    /** @brief Percent-encode a string per RFC 3986 for form-urlencoded OAuth bodies and URL query parameters. */
    static std::string urlEncode(const std::string& value);

    // --- IUploader Interface ---
    /** @brief Return canonical sink identifier ("wahoo"). */
    const char* serviceId() const override { return "wahoo"; }
    /** @brief Return human-readable service name ("Wahoo Cloud"). */
    const char* name() const override { return "Wahoo Cloud"; }
    /** @brief Static helper returning human-readable service name ("Wahoo Cloud"). */
    static const char* serviceName() { return "Wahoo Cloud"; }
    /** @brief Return true when enabled and client_id + client_secret are configured. */
    bool isConfigured() const override;
    /** @brief Return true when OAuth refresh_token is present. */
    bool isAuthenticated() const override;
    /** @brief Return true if access_token is empty or expires within TOKEN_EXPIRY_MARGIN_S of now_epoch_s. */
    bool needsTokenRefresh(uint32_t now_epoch_s) const override;

    /** @brief POST compressed `.tcx.gz` workout upload to Wahoo `/v1/workouts`. */
    UploadStageResult postUpload(
        uint32_t session_id,
        const std::string& tcx_gz_path,
        uint32_t timeout_ms,
        std::string& out_upload_id,
        std::string& err_msg) override;

    /** @brief Confirm upload status synchronously (returns SUCCESS immediately). */
    UploadStageResult pollUploadStatus(
        const std::string& upload_id,
        uint32_t timeout_ms,
        std::string& out_activity_id,
        std::string& err_msg) override;

    /** @brief Forward framework transport client (WiFiClientSecure*) to IHttpClient. */
    void setTransportContext(void* client_ctx) override;

    // --- IConfigurable ("echenon_wahoo", schema v1) ---
    /** @brief Return configuration namespace ("echenon_wahoo"). */
    const char* getConfigNamespace() const override { return "echenon_wahoo"; }
    /** @brief Return configuration schema version (1). */
    int getSchemaVersion() const override { return 1; }
    /** @brief Alias for getSchemaVersion(). */
    int getConfigSchemaVersion() const { return getSchemaVersion(); }
    /** @brief Apply persisted non-secret metadata (enabled, client_id, expires_at, athlete_name, redirect_uri). */
    void applyConfig(const JsonObject& section) override;
    /** @brief Serialize non-secret metadata into JSON object. */
    void serializeConfig(JsonObject& section) const override;
    /** @brief Alias for serializeConfig(). */
    void buildConfig(JsonObject& section) const { serializeConfig(section); }
    /** @brief Reset non-secret configuration fields to defaults. */
    void resetConfig() override;

private:
    UploadStageResult handleTokenResponse(const std::string& json_body, std::string& err_msg);
    bool registerSecretWithRedactor(const std::string& secret, const char* secret_label);
    std::string generateRandomStateHex();
    uint32_t nextRandomU32();
    bool readTcxGzFile(const std::string& path, std::vector<uint8_t>& out_bytes) const;

    InMemorySecretStore _defaultSecretStore;
#if defined(ESP_PLATFORM)
    KeyManagerSecretStore _keyManagerSecretStore{"wahoo."};
    EspUploaderHttpClient _espHttpClient;
#endif
    ISecretStore*       _secretStore    = nullptr;
    KeyManager*         _keyManager     = nullptr;
    IHttpClient*        _httpClient     = nullptr;
    IRideFileSystem*    _fs             = nullptr;

    SecretRegistrarFn   _secretRegistrar    = nullptr;
    void*               _secretRegistrarCtx = nullptr;
    MetadataSaveFn      _metadataSaveFn     = nullptr;
    void*               _metadataSaveCtx    = nullptr;
    RandomU32Fn         _randomU32Fn        = nullptr;
    void*               _randomU32Ctx       = nullptr;

    bool        _enabled        = true;
    std::string _clientId;
    std::string _clientSecret;
    std::string _accessToken;
    std::string _refreshToken;
    uint32_t    _tokenExpiresAt = 0;
    std::string _athleteName;
    std::string _redirectUri;

    std::string _pendingState;
    uint32_t    _stateIssuedMs  = 0;
    bool        _stateActive    = false;

    uint32_t    _redactorWarningCount = 0;
    bool        _redactorSaturated    = false;
    std::string _lastRedactorWarning;
};

} // namespace echenon
