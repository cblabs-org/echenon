#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/EspUploaderHttpClient.hpp
 * Description: Shared ESP32 HTTPS client adapter wrapping FrameworkSecureClient + HTTPClient for cloud uploaders.
 *
 * Exported Functions/Classes:
 * - EspUploaderHttpClient: ESP32 HTTPS transport implementing IHttpClient
 *
 *   IHttpClient:
 *   - setTransportContext():     Bind shared framework WiFiClientSecure* context
 *   - postForm():                POST application/x-www-form-urlencoded request
 *   - postMultipart():           POST multipart/form-data file upload request
 *   - getJson():                 GET JSON endpoint with optional Bearer token
 *
 *   Own Public API:
 *   - postBinaryWithBasicAuth(): POST raw binary payload with HTTP Basic Auth
 */

#include "UploadCore/UploadTransport.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

#if defined(ESP_PLATFORM)
#include <WiFiClient.h>
#endif

namespace echenon {

/**
 * @brief IHttpClient implementation using FrameworkSecureClient with the default
 *        TLS certificate bundle (zero setInsecure()) and ESP32 HTTPClient.
 *
 * Each uploader owns its own EspUploaderHttpClient instance so transport
 * context state is never shared across uploaders.
 */
class EspUploaderHttpClient : public IHttpClient {
public:
    /** @brief Default constructor. */
    EspUploaderHttpClient() = default;
    /** @brief Default virtual destructor. */
    ~EspUploaderHttpClient() override = default;

    /** @brief Store the framework-managed TLS client pointer used for outbound HTTPS calls. */
    void setTransportContext(void* client_ctx) override;

    /** @brief Execute an HTTP POST with an application/x-www-form-urlencoded body. */
    HttpResponse postForm(
        const std::string& url,
        const std::string& form_body,
        uint32_t timeout_ms) override;

    /** @brief Execute an HTTP POST multipart/form-data upload request. */
    HttpResponse postMultipart(
        const MultipartUploadRequest& req,
        uint32_t timeout_ms) override;

    /** @brief Execute an HTTP GET request expecting a JSON response with Bearer authorization. */
    HttpResponse getJson(
        const std::string& url,
        const std::string& bearer_token,
        uint32_t timeout_ms) override;

    /** @brief POST raw binary data with HTTP Basic Auth (used by Intervals.icu). */
    HttpResponse postBinaryWithBasicAuth(
        const std::string& url,
        const std::string& auth_header,
        const uint8_t* data,
        size_t data_len,
        uint32_t timeout_ms);

private:
#if defined(ESP_PLATFORM)
    WiFiClient* _sharedClient = nullptr;
#else
    void* _sharedClient = nullptr;
#endif
};

} // namespace echenon
