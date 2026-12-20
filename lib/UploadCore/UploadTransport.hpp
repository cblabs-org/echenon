#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: lib/UploadCore/UploadTransport.hpp
 * Description: Pure host-testable secret store and HTTP transport abstractions shared by cloud uploaders.
 */

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace echenon {

// =============================================================================
// Secret Store Abstraction (KeyManager on ESP32, Injectable Spy in Native Tests)
// =============================================================================

/**
 * @brief Interface for encrypted secret persistence (SPEC.md §10.4).
 *
 * Keys used by StravaUploader:
 * - "client_secret" ("strava.client_secret" in KeyManager)
 * - "refresh_token" ("strava.refresh_token" in KeyManager)
 * - "access_token"  ("strava.access_token" in KeyManager)
 */
class ISecretStore {
public:
    virtual ~ISecretStore() = default;
    /// Persist secret value under key; return true on success.
    virtual bool putSecret(const std::string& key, const std::string& value) = 0;
    /// Retrieve secret value for key (empty string if absent).
    virtual std::string getSecret(const std::string& key) const = 0;
    /// Delete secret entry for key; return true on success.
    virtual bool deleteSecret(const std::string& key) = 0;
};

/**
 * @brief Default in-memory secret store used when no external ISecretStore or
 *        KeyManager is attached.
 */
class InMemorySecretStore : public ISecretStore {
public:
    /// Store secret value under key in memory.
    bool putSecret(const std::string& key, const std::string& value) override {
        if (key.empty()) return false;
        _secrets[key] = value;
        return true;
    }

    /// Retrieve secret value from in-memory map.
    std::string getSecret(const std::string& key) const override {
        auto it = _secrets.find(key);
        return (it != _secrets.end()) ? it->second : std::string{};
    }

    /// Remove secret key from in-memory map.
    bool deleteSecret(const std::string& key) override {
        _secrets.erase(key);
        return true;
    }

    /// Remove all stored secrets from memory.
    void clear() { _secrets.clear(); }
    /// Return number of stored secret entries.
    size_t size() const { return _secrets.size(); }

private:
    std::map<std::string, std::string> _secrets;
};

// =============================================================================
// Injectable HTTP Transport Abstraction (TLS Cert Bundle on ESP32, Mock on Host)
// =============================================================================

/// HTTP client response tuple returned by IHttpClient transport methods.
struct HttpResponse {
    int         status_code = 0; ///< HTTP status code (<=0 on transport error)
    std::string body;            ///< Response payload body
    std::string error;           ///< Transport error description when status_code <= 0
};

/// Multipart/form-data upload descriptor built for Strava/Wahoo `.tcx.gz` uploads.
struct MultipartUploadRequest {
    std::string          url;              ///< Target HTTPS upload endpoint URL
    std::string          bearer_token;     ///< OAuth2 Bearer access token
    std::string          boundary;         ///< Multipart form-data boundary string
    std::string          content_type;     ///< "multipart/form-data; boundary=..."
    std::string          data_type;        ///< "tcx.gz"
    std::string          external_id;      ///< "echenon_<session_id>.tcx.gz"
    std::string          trainer;          ///< "1"
    std::string          file_path;        ///< "/rides/ride_<session_id>.tcx.gz"
    std::string          file_name;        ///< "echenon_<session_id>.tcx.gz"
    std::string          multipart_header; ///< Pre-file multipart preamble
    std::string          multipart_footer; ///< Post-file multipart closing boundary
    std::vector<uint8_t> file_data;        ///< Compressed .tcx.gz payload bytes
};

/**
 * @brief Injectable HTTPS client abstraction (ESP32 HTTPClient + cert bundle vs host mock).
 */
class IHttpClient {
public:
    virtual ~IHttpClient() = default;

    /// Execute an application/x-www-form-urlencoded POST request.
    virtual HttpResponse postForm(
        const std::string& url,
        const std::string& form_body,
        uint32_t timeout_ms) = 0;

    /// Execute a multipart/form-data file upload POST request with Bearer auth.
    virtual HttpResponse postMultipart(
        const MultipartUploadRequest& req,
        uint32_t timeout_ms) = 0;

    /// Execute a GET request returning JSON with Bearer auth.
    virtual HttpResponse getJson(
        const std::string& url,
        const std::string& bearer_token,
        uint32_t timeout_ms) = 0;

    /// Optional hook to receive framework transport client (e.g. WiFiClientSecure*).
    virtual void setTransportContext(void* client_ctx) {
        (void)client_ctx;
    }
};

/// Concatenate multipart header, binary file payload, and closing footer into a single body string.
inline std::string assembleMultipartBody(const MultipartUploadRequest& req) {
    std::string body;
    body.reserve(req.multipart_header.size() + req.file_data.size() + req.multipart_footer.size());
    body.append(req.multipart_header);
    if (!req.file_data.empty()) {
        body.append(reinterpret_cast<const char*>(req.file_data.data()), req.file_data.size());
    }
    body.append(req.multipart_footer);
    return body;
}

} // namespace echenon
