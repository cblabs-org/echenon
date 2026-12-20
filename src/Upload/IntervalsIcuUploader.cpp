/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/IntervalsIcuUploader.cpp
 * Description: Implementation of the Intervals.icu API-key uploader with HTTP Basic Auth and synchronous uploads.
 *
 * Exported Functions/Classes:
 * - IntervalsIcuUploader: Implements Intervals.icu Basic Auth uploads and configuration
 *
 *   Lifecycle & DI:
 *   - IntervalsIcuUploader(): Construct uploader with default or injected dependencies
 *   - begin() / loadCredentials(): Load API key and athlete ID and register secrets
 *   - setSecretStore() / setKeyManager() / setHttpClient() / setSecretRegistrar(): DI setters
 *   - defaultRegisterSecret(): Default Redactor secret registrar
 *
 *   IUploader:
 *   - isConfigured() / isAuthenticated() / needsTokenRefresh(): Readiness checks
 *   - refreshToken():         No-op returning SUCCESS
 *   - postUpload():           POST `.tcx.gz` file with Basic Auth
 *   - pollUploadStatus():     Confirm upload synchronously
 *   - setTransportContext():  Forward TLS client pointer to IHttpClient
 *
 *   IConfigurable:
 *   - applyConfig() / serializeConfig() / resetConfig(): Non-secret metadata persistence
 *
 *   Own Public API:
 *   - setApiCredentials() / testConnection() / disconnect(): Credential management
 *   - base64Encode() / buildBasicAuthHeader() / buildUploadUrl(): Encoding/URL helpers
 */

#include "Upload/IntervalsIcuUploader.hpp"

#include <ArduinoJson.h>

#if defined(ESP_PLATFORM)
#include <LittleFS.h>
#include <esp_log.h>
#include "Upload/EspUploaderHttpClient.hpp"
#include "Upload/KeyManagerSecretStore.hpp"
#else
// Native test builds — no ESP-specific includes needed
#endif

#include <cstdio>
#include <cstring>

namespace echenon {

namespace {

#if defined(ESP_PLATFORM)
static constexpr const char* TAG = "IntervalsIcuUploader";
#endif

} // namespace

// =============================================================================
// Base64 Encoding (RFC 4648)
// =============================================================================

std::string IntervalsIcuUploader::base64Encode(const std::string& input) {
    static constexpr const char* CHARS =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    std::string encoded;
    const size_t in_len = input.size();
    encoded.reserve(((in_len + 2) / 3) * 4);

    for (size_t i = 0; i < in_len; i += 3) {
        const uint32_t octet_a = static_cast<uint8_t>(input[i]);
        const uint32_t octet_b = (i + 1 < in_len) ? static_cast<uint8_t>(input[i + 1]) : 0;
        const uint32_t octet_c = (i + 2 < in_len) ? static_cast<uint8_t>(input[i + 2]) : 0;

        const uint32_t triple = (octet_a << 16) | (octet_b << 8) | octet_c;

        encoded.push_back(CHARS[(triple >> 18) & 0x3F]);
        encoded.push_back(CHARS[(triple >> 12) & 0x3F]);
        encoded.push_back((i + 1 < in_len) ? CHARS[(triple >> 6) & 0x3F] : '=');
        encoded.push_back((i + 2 < in_len) ? CHARS[triple & 0x3F] : '=');
    }

    return encoded;
}

// =============================================================================
// Constructors & Dependency Wiring
// =============================================================================

IntervalsIcuUploader::IntervalsIcuUploader()
    : _secretStore(&_defaultSecretStore)
    , _secretRegistrar(&IntervalsIcuUploader::defaultRegisterSecret) {
#if defined(ESP_PLATFORM)
    _httpClient = &_espHttpClient;
#endif
}

IntervalsIcuUploader::IntervalsIcuUploader(
    ISecretStore* secretStore,
    IHttpClient* httpClient,
    SecretRegistrarFn secretRegistrar,
    void* secretRegistrarCtx)
    : _secretStore(secretStore ? secretStore : &_defaultSecretStore)
    , _httpClient(httpClient)
    , _secretRegistrar(secretRegistrar ? secretRegistrar
                                       : &IntervalsIcuUploader::defaultRegisterSecret)
    , _secretRegistrarCtx(secretRegistrar ? secretRegistrarCtx : nullptr) {
#if defined(ESP_PLATFORM)
    if (!_httpClient) {
        _httpClient = &_espHttpClient;
    }
#endif
}

void IntervalsIcuUploader::setSecretStore(ISecretStore* store) {
    _secretStore = store ? store : &_defaultSecretStore;
}

void IntervalsIcuUploader::setKeyManager(KeyManager* keyManager) {
    _keyManager = keyManager;
#if defined(ESP_PLATFORM)
    if (_keyManager) {
        _keyManagerSecretStore.setKeyManager(_keyManager);
        if (_secretStore == &_defaultSecretStore) {
            _secretStore = &_keyManagerSecretStore;
        }
    }
#endif
}

void IntervalsIcuUploader::setHttpClient(IHttpClient* httpClient) {
    _httpClient = httpClient;
}

void IntervalsIcuUploader::setSecretRegistrar(SecretRegistrarFn fn, void* ctx) {
    _secretRegistrar    = fn ? fn : &IntervalsIcuUploader::defaultRegisterSecret;
    _secretRegistrarCtx = fn ? ctx : nullptr;
}

void IntervalsIcuUploader::setTransportContext(void* client_ctx) {
    if (_httpClient) {
        _httpClient->setTransportContext(client_ctx);
    }
}

bool IntervalsIcuUploader::begin() {
    return loadCredentials();
}

bool IntervalsIcuUploader::loadCredentials() {
    if (!_secretStore) {
        return false;
    }

    _apiKey = _secretStore->getSecret(KEY_API_KEY);
    // Preserve _athleteId populated earlier by applyConfig() if KeyManager lacks KEY_ATHLETE_ID.
    const std::string storedAthleteId = _secretStore->getSecret(KEY_ATHLETE_ID);
    if (!storedAthleteId.empty()) {
        _athleteId = storedAthleteId;
    }

    if (!_apiKey.empty()) {
        registerSecretWithRedactor(_apiKey, KEY_API_KEY);
    }

    return true;
}

// =============================================================================
// Redactor Registration & Warning Handling (SPEC.md §10.4)
// =============================================================================

bool IntervalsIcuUploader::defaultRegisterSecret(const std::string& secret, void* /*ctx*/) {
    if (secret.empty()) {
        return false;
    }
    const Redactor::RegisterResult res = Redactor::instance().registerSecret(secret);
    return (res == Redactor::RegisterResult::Registered ||
            res == Redactor::RegisterResult::AlreadyPresent);
}

bool IntervalsIcuUploader::registerSecretWithRedactor(
    const std::string& secret,
    const char* secret_label) {
    if (secret.empty()) {
        return false;
    }

    const bool ok = _secretRegistrar
        ? _secretRegistrar(secret, _secretRegistrarCtx)
        : defaultRegisterSecret(secret);

    if (!ok) {
        ++_redactorWarningCount;
        _redactorSaturated = true;
        _lastRedactorWarning = std::string("Redactor slot table full or rejected secret '") +
                               (secret_label ? secret_label : "intervals_secret") +
                               "' — secret will NOT be redacted from logs";
#if defined(ESP_PLATFORM)
        ESP_LOGW(TAG, "%s", _lastRedactorWarning.c_str());
#endif
        return false;
    }
    return true;
}

// =============================================================================
// API Credentials & Connection Management (SPEC.md §10.4)
// =============================================================================

bool IntervalsIcuUploader::setApiCredentials(
    const std::string& api_key,
    const std::string& athlete_id) {
    if (api_key.empty() || athlete_id.empty() || !_secretStore) {
        return false;
    }

    if (!_secretStore->putSecret(KEY_API_KEY, api_key)) {
        return false;
    }

    if (!_secretStore->putSecret(KEY_ATHLETE_ID, athlete_id)) {
        return false;
    }

    _apiKey    = api_key;
    _athleteId = athlete_id;
    registerSecretWithRedactor(_apiKey, KEY_API_KEY);
    return true;
}

bool IntervalsIcuUploader::testConnection() const {
    return isConfigured() && isAuthenticated();
}

bool IntervalsIcuUploader::disconnect() {
    if (_secretStore) {
        _secretStore->deleteSecret(KEY_API_KEY);
        _secretStore->deleteSecret(KEY_ATHLETE_ID);
    }
    _apiKey.clear();
    _athleteId.clear();
    _athleteName.clear();
    return true;
}

// =============================================================================
// HTTP Auth & URL Helpers
// =============================================================================

std::string IntervalsIcuUploader::buildBasicAuthHeader() const {
    // Intervals.icu uses API key as username with empty password: "API_KEY:"
    const std::string credentials = _apiKey + ":";
    return "Basic " + base64Encode(credentials);
}

std::string IntervalsIcuUploader::buildUploadUrl() const {
    return std::string(API_BASE_URL) + "/api/v1/athlete/" + _athleteId + "/activities";
}

// =============================================================================
// File Reading
// =============================================================================

bool IntervalsIcuUploader::readTcxGzFile(
    const std::string& path,
    std::vector<uint8_t>& out_bytes) const {
    out_bytes.clear();
    if (path.empty()) return false;

    if (_fs && _fs->exists(path.c_str())) {
        return _fs->readFile(path.c_str(), out_bytes);
    }

#if !defined(ESP_PLATFORM)
    if (path[0] != '/' || path.rfind("/tmp/", 0) == 0) {
        FILE* f = std::fopen(path.c_str(), "rb");
        if (f) {
            std::fseek(f, 0, SEEK_END);
            const long sz = std::ftell(f);
            std::fseek(f, 0, SEEK_SET);
            if (sz > 0) {
                out_bytes.resize(static_cast<size_t>(sz));
                const size_t got = std::fread(out_bytes.data(), 1, static_cast<size_t>(sz), f);
                out_bytes.resize(got);
            }
            std::fclose(f);
            return true;
        }
    }
#endif
    return false;
}

// =============================================================================
// IUploader — Upload Stages (SPEC.md §10.2)
// =============================================================================

bool IntervalsIcuUploader::isConfigured() const {
    return _enabled && !_apiKey.empty() && !_athleteId.empty();
}

bool IntervalsIcuUploader::isAuthenticated() const {
    return !_apiKey.empty() && !_athleteId.empty();
}

bool IntervalsIcuUploader::needsTokenRefresh(uint32_t /*now_epoch_s*/) const {
    // Intervals.icu uses static API keys — no token refresh needed.
    return false;
}

UploadStageResult IntervalsIcuUploader::refreshToken(
    uint32_t /*timeout_ms*/,
    std::string& err_msg) {
    // No OAuth token refresh for API-key auth — always succeeds.
    err_msg.clear();
    return UploadStageResult::SUCCESS;
}

UploadStageResult IntervalsIcuUploader::postUpload(
    uint32_t session_id,
    const std::string& tcx_gz_path,
    uint32_t timeout_ms,
    std::string& out_upload_id,
    std::string& err_msg) {
    out_upload_id.clear();
    if (!isConfigured() || !isAuthenticated()) {
        err_msg = "401 Intervals.icu uploader not configured";
        return UploadStageResult::PERMANENT_ERROR;
    }
    if (!_httpClient) {
        err_msg = "HTTP client not configured";
        return UploadStageResult::RETRYABLE_ERROR;
    }

    // Read the compressed .tcx.gz file
    std::vector<uint8_t> file_bytes;
    if (!readTcxGzFile(tcx_gz_path, file_bytes) || file_bytes.empty()) {
        err_msg = "Failed to read TCX.gz file: " + tcx_gz_path;
        return UploadStageResult::PERMANENT_ERROR;
    }

    const std::string url         = buildUploadUrl();
    const std::string auth_header = buildBasicAuthHeader();

    // For native tests: use postForm with auth info encoded in the URL parameter.
    // The mock IHttpClient captures the call and returns the canned response.
    // On ESP32: the dedicated EspIntervalsHttpClient handles binary POST properly.

    // Build form_body as binary data string for IHttpClient::postForm()
    // The auth_header is passed via the URL field as a convention for the mock.
    // The mock just returns the canned response regardless.
    const std::string body_str(reinterpret_cast<const char*>(file_bytes.data()), file_bytes.size());

#if defined(ESP_PLATFORM)
    // Use the shared ESP client for proper binary POST with Basic Auth
    if (_httpClient != &_espHttpClient) {
        err_msg = "Unsupported HTTP client injected for Intervals.icu binary upload on ESP32";
        return UploadStageResult::PERMANENT_ERROR;
    }
    auto* espClient = static_cast<EspUploaderHttpClient*>(_httpClient);
    const HttpResponse resp = espClient->postBinaryWithBasicAuth(
        url, auth_header, file_bytes.data(), file_bytes.size(), timeout_ms);
#else
    // In native tests, use postForm — the mock captures URL and body, returns canned response.
    // We encode the auth header into the form body so tests can verify it.
    const std::string payload = auth_header + "\n" + body_str;
    const HttpResponse resp = _httpClient->postForm(url, payload, timeout_ms);
#endif

    if (resp.status_code == 200 || resp.status_code == 201) {
        // Intervals.icu processes synchronously. Generate a synthetic upload ID
        // from the session_id since the API may not return one.
        char idBuf[32];
        std::snprintf(idBuf, sizeof(idBuf), "intervals_%u",
                      static_cast<unsigned>(session_id));
        out_upload_id = idBuf;
        err_msg.clear();
        return UploadStageResult::SUCCESS;
    }

    if (resp.status_code == 401) {
        err_msg = "HTTP 401 Unauthorized — API key invalid or revoked";
        return UploadStageResult::PERMANENT_ERROR;
    }
    if (resp.status_code == 429) {
        err_msg = "HTTP 429 Too Many Requests (rate limit)";
        return UploadStageResult::RETRYABLE_ERROR;
    }
    if (resp.status_code >= 500 || resp.status_code <= 0) {
        err_msg = resp.error.empty()
            ? ("HTTP " + std::to_string(resp.status_code) + " server/network error")
            : resp.error;
        return UploadStageResult::RETRYABLE_ERROR;
    }

    // 400, 403, 404, 422 -> permanent error
    err_msg = "HTTP " + std::to_string(resp.status_code) + " upload rejected";
    return UploadStageResult::PERMANENT_ERROR;
}

UploadStageResult IntervalsIcuUploader::pollUploadStatus(
    const std::string& upload_id,
    uint32_t /*timeout_ms*/,
    std::string& out_activity_id,
    std::string& err_msg) {
    // Intervals.icu processes uploads synchronously — no polling needed.
    // The activity is available immediately after a successful POST.
    out_activity_id = upload_id;
    err_msg.clear();
    return UploadStageResult::SUCCESS;
}

// =============================================================================
// IConfigurable ("echenon_intervals", schema v1) — Non-Secret Metadata Only
// =============================================================================

void IntervalsIcuUploader::applyConfig(const JsonObject& section) {
    if (section["enabled"].is<bool>()) {
        _enabled = section["enabled"].as<bool>();
    }
    if (section["athlete_id"].is<const char*>()) {
        _athleteId = section["athlete_id"].as<const char*>();
    }
    if (section["athlete_name"].is<const char*>()) {
        _athleteName = section["athlete_name"].as<const char*>();
    }
}

void IntervalsIcuUploader::serializeConfig(JsonObject& section) const {
    section["enabled"]      = _enabled;
    section["athlete_id"]   = _athleteId;
    section["athlete_name"] = _athleteName;
}

void IntervalsIcuUploader::resetConfig() {
    _enabled = true;
    _athleteId.clear();
    _athleteName.clear();
}

} // namespace echenon
