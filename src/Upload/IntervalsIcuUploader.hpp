#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/IntervalsIcuUploader.hpp
 * Description: Intervals.icu API-key uploader implementing IUploader and IConfigurable ("echenon_intervals") with HTTP Basic Auth and Redactor protection (SPEC.md §10.2, §10.4).
 *
 * Exported Functions/Classes:
 * - IntervalsIcuUploader: Cloud activity uploader for Intervals.icu using HTTP Basic Auth
 *
 *   Lifecycle & DI:
 *   - IntervalsIcuUploader(): Construct uploader with default or injected dependencies
 *   - begin():                Load persisted credentials and register secrets with Redactor
 *   - loadCredentials():      Reload API key and athlete ID from ISecretStore
 *   - setSecretStore() / getSecretStore(): Inject or inspect ISecretStore
 *   - setKeyManager() / getKeyManager():   Attach or inspect KeyManager
 *   - setHttpClient() / getHttpClient():   Inject or inspect IHttpClient
 *   - setFileSystem() / getFileSystem():   Attach or inspect IRideFileSystem
 *   - setSecretRegistrar() / defaultRegisterSecret(): Redactor registration hooks
 *
 *   IUploader:
 *   - serviceId():            Return canonical sink ID ("intervals")
 *   - name():                 Return display name ("Intervals.icu")
 *   - isEnabled():            Return true if auto-upload sink is enabled
 *   - isConfigured():         Return true when enabled with API key and athlete ID
 *   - isAuthenticated():      Return true when API key and athlete ID are present
 *   - needsTokenRefresh():    Return false (static API key)
 *   - refreshToken():         No-op returning SUCCESS
 *   - postUpload():           POST compressed `.tcx.gz` file with Basic Auth
 *   - pollUploadStatus():     Confirm upload synchronously (SUCCESS)
 *   - setTransportContext():  Forward TLS client pointer to IHttpClient
 *
 *   IConfigurable:
 *   - getConfigNamespace():   Return namespace ("echenon_intervals")
 *   - getSchemaVersion():     Return schema version (1)
 *   - applyConfig():          Apply persisted non-secret metadata
 *   - serializeConfig():      Serialize non-secret metadata into JSON
 *   - resetConfig():          Reset non-secret metadata to defaults
 *
 *   Own Public API:
 *   - setApiCredentials():    Persist API key and athlete ID and register with Redactor
 *   - testConnection():       Verify required credentials are present
 *   - disconnect():           Clear API key and athlete ID
 *   - getApiKey() / getAthleteId() / getAthleteName() / setAthleteName(): Credential accessors
 *   - setEnabled():           Toggle sink enable flag
 *   - getRedactorWarningCount() / isRedactorSaturated() / getLastRedactorWarning(): Redactor telemetry
 *   - base64Encode() / buildBasicAuthHeader() / buildUploadUrl(): Request encoding helpers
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
// IntervalsIcuUploader (SPEC.md §10.2, §10.4)
// =============================================================================

/**
 * @brief Cloud activity uploader for Intervals.icu using HTTP Basic Auth
 *        (`API_KEY:`) and encrypted KeyManager/ISecretStore credential storage.
 */
class IntervalsIcuUploader : public IUploader, public IConfigurable {
public:
    // --- Constants ---
    static constexpr const char* API_BASE_URL = "https://intervals.icu"; ///< Intervals.icu HTTPS API base URL

    static constexpr const char* KEY_API_KEY    = "intervals.api_key";    ///< KeyManager/ISecretStore key for API key
    static constexpr const char* KEY_ATHLETE_ID = "intervals.athlete_id"; ///< KeyManager/ISecretStore key for athlete ID

    /** @brief Callback invoked to register a secret with the Redactor; returns true if protected. */
    using SecretRegistrarFn = bool(*)(const std::string& secret, void* ctx);

    /** @brief Default constructor using in-memory secret store and default Redactor registrar. */
    IntervalsIcuUploader();
    /** @brief Construct IntervalsIcuUploader with injectable secret store, HTTP client, and Redactor registrar. */
    explicit IntervalsIcuUploader(ISecretStore* secretStore,
                                  IHttpClient* httpClient = nullptr,
                                  SecretRegistrarFn secretRegistrar = nullptr,
                                  void* secretRegistrarCtx = nullptr);
    /** @brief Default destructor. */
    ~IntervalsIcuUploader() override = default;

    // --- Dependency Injection & Initialization ---
    /** @brief Load persisted API credentials from ISecretStore and register API key with Redactor. */
    bool begin();
    /** @brief Reload API key and athlete ID from ISecretStore. */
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

    /** @brief Default Redactor registration helper wrapping Redactor::instance().registerSecret(). */
    static bool defaultRegisterSecret(const std::string& secret, void* ctx = nullptr);

    // --- API Credentials (SPEC.md §10.4) ---

    /** @brief Save API key and athlete ID (persists via ISecretStore and registers with Redactor). */
    bool setApiCredentials(const std::string& api_key, const std::string& athlete_id);

    /** @brief Test connectivity by verifying credentials are present (no-op network call for sync API). */
    bool testConnection() const;

    /** @brief Disconnect: clear API key and athlete ID from secret store and in-memory state. */
    bool disconnect();

    // --- Accessors ---
    /** @brief Return configured Intervals.icu API key. */
    const std::string& getApiKey() const { return _apiKey; }
    /** @brief Return configured Intervals.icu athlete ID (e.g. "i12345" or "0"). */
    const std::string& getAthleteId() const { return _athleteId; }
    /** @brief Return optional athlete display name. */
    const std::string& getAthleteName() const { return _athleteName; }
    /** @brief Set optional athlete display name. */
    void setAthleteName(const std::string& name) { _athleteName = name; }

    /** @brief Return true if Intervals.icu auto-upload sink is enabled. */
    bool isEnabled() const override { return _enabled; }
    /** @brief Enable or disable the Intervals.icu upload sink. */
    void setEnabled(bool enabled) { _enabled = enabled; }

    /** @brief Return count of Redactor registration warnings encountered. */
    uint32_t getRedactorWarningCount() const { return _redactorWarningCount; }
    /** @brief Return true if Redactor secret slot table reached saturation. */
    bool isRedactorSaturated() const { return _redactorSaturated; }
    /** @brief Return most recent Redactor warning message. */
    const std::string& getLastRedactorWarning() const { return _lastRedactorWarning; }

    // --- Base64 Encoding Helper ---

    /** @brief Encode binary data as Base64 (RFC 4648). Used for HTTP Basic Auth header. */
    static std::string base64Encode(const std::string& input);

    /** @brief Build the HTTP Basic Auth header value: "Basic base64(api_key:)". */
    std::string buildBasicAuthHeader() const;

    /** @brief Build the upload URL for the configured athlete ID. */
    std::string buildUploadUrl() const;

    // --- IUploader Interface ---
    /** @brief Return canonical sink identifier ("intervals"). */
    const char* serviceId() const override { return "intervals"; }
    /** @brief Return human-readable service name ("Intervals.icu"). */
    const char* name() const override { return "Intervals.icu"; }
    /** @brief Return true when enabled and API key + athlete ID are present. */
    bool isConfigured() const override;
    /** @brief Return true when API key and athlete ID are present. */
    bool isAuthenticated() const override;
    /** @brief Return false (Intervals.icu uses static API keys without token expiry). */
    bool needsTokenRefresh(uint32_t now_epoch_s) const override;

    /** @brief No-op OAuth token refresh (static API key; always returns SUCCESS). */
    UploadStageResult refreshToken(uint32_t timeout_ms, std::string& err_msg) override;

    /** @brief POST compressed `.tcx.gz` activity file with HTTP Basic Auth. */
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

    // --- IConfigurable ("echenon_intervals", schema v1) ---
    /** @brief Return configuration namespace ("echenon_intervals"). */
    const char* getConfigNamespace() const override { return "echenon_intervals"; }
    /** @brief Return configuration schema version (1). */
    int getSchemaVersion() const override { return 1; }
    /** @brief Apply persisted non-secret metadata (enabled, athlete_id, athlete_name). */
    void applyConfig(const JsonObject& section) override;
    /** @brief Serialize non-secret metadata into JSON object. */
    void serializeConfig(JsonObject& section) const override;
    /** @brief Reset non-secret configuration fields to defaults. */
    void resetConfig() override;

private:
    bool registerSecretWithRedactor(const std::string& secret, const char* secret_label);
    bool readTcxGzFile(const std::string& path, std::vector<uint8_t>& out_bytes) const;

    InMemorySecretStore _defaultSecretStore;
#if defined(ESP_PLATFORM)
    KeyManagerSecretStore _keyManagerSecretStore{"intervals."};
    EspUploaderHttpClient _espHttpClient;
#endif
    ISecretStore*       _secretStore = nullptr;
    IHttpClient*        _httpClient  = nullptr;
    IRideFileSystem*    _fs          = nullptr;
    KeyManager*         _keyManager  = nullptr;

    SecretRegistrarFn   _secretRegistrar    = nullptr;
    void*               _secretRegistrarCtx = nullptr;

    bool        _enabled = true;
    std::string _apiKey;
    std::string _athleteId;
    std::string _athleteName;

    uint32_t    _redactorWarningCount = 0;
    bool        _redactorSaturated    = false;
    std::string _lastRedactorWarning;
};

} // namespace echenon
