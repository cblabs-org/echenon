#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/EspUploaderHttpClient.hpp
 * Description: Shared ESP32 HTTPS client adapter wrapping FrameworkSecureClient + HTTPClient for cloud uploaders.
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
    EspUploaderHttpClient() = default;
    ~EspUploaderHttpClient() override = default;

    void setTransportContext(void* client_ctx) override;

    HttpResponse postForm(
        const std::string& url,
        const std::string& form_body,
        uint32_t timeout_ms) override;

    HttpResponse postMultipart(
        const MultipartUploadRequest& req,
        uint32_t timeout_ms) override;

    HttpResponse getJson(
        const std::string& url,
        const std::string& bearer_token,
        uint32_t timeout_ms) override;

    /// POST raw binary data with HTTP Basic Auth (used by Intervals.icu).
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
