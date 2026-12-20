/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/EspUploaderHttpClient.cpp
 * Description: ESP32 HTTPS client implementation shared by Strava, Intervals.icu, and Wahoo uploaders.
 *
 * Exported Functions/Classes:
 * - EspUploaderHttpClient: Implements IHttpClient HTTPS operations on ESP32
 *
 *   IHttpClient:
 *   - setTransportContext():     Store shared framework WiFiClient* context
 *   - postForm():                POST form-urlencoded body via HTTPClient
 *   - postMultipart():           POST multipart/form-data payload via HTTPClient
 *   - getJson():                 GET JSON response with Bearer auth header
 *
 *   Own Public API:
 *   - postBinaryWithBasicAuth(): POST raw binary payload with HTTP Basic Auth
 */

#include "Upload/EspUploaderHttpClient.hpp"

#if defined(ESP_PLATFORM)

#include <HTTPClient.h>
#include <LittleFS.h>
#include <WiFiClientSecure.h>
#include <esp_crt_bundle.h>
#include "types/FrameworkSecureClient.hpp"

namespace echenon {

void EspUploaderHttpClient::setTransportContext(void* client_ctx) {
    _sharedClient = static_cast<WiFiClient*>(client_ctx);
}

HttpResponse EspUploaderHttpClient::postForm(
    const std::string& url,
    const std::string& form_body,
    uint32_t timeout_ms) {
    HttpResponse out{};
    FrameworkSecureClient localClient;
    WiFiClient* activeClient = _sharedClient;
    if (!activeClient) {
        localClient.useDefaultCertBundle();
        localClient.setTimeout(timeout_ms / 1000u + 1u);
        activeClient = &localClient;
    }

    HTTPClient http;
    http.setTimeout(static_cast<uint16_t>(timeout_ms > 0 ? timeout_ms : 8000u));
    if (!http.begin(*activeClient, url.c_str())) {
        out.status_code = 0;
        out.error       = "HTTPClient begin failed";
        return out;
    }

    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    out.status_code = http.POST(
        reinterpret_cast<uint8_t*>(const_cast<char*>(form_body.data())),
        form_body.size());
    if (out.status_code > 0) {
        out.body = http.getString().c_str();
    } else {
        out.error = http.errorToString(out.status_code).c_str();
    }
    http.end();
    return out;
}

HttpResponse EspUploaderHttpClient::postMultipart(
    const MultipartUploadRequest& req,
    uint32_t timeout_ms) {
    HttpResponse out{};
    std::string payload = echenon::assembleMultipartBody(req);
    if (req.file_data.empty() && !req.file_path.empty()) {
        if (!LittleFS.exists(req.file_path.c_str())) {
            out.status_code = 0;
            out.error       = "TCX.gz file not found on LittleFS";
            return out;
        }
        File f = LittleFS.open(req.file_path.c_str(), "r");
        if (!f) {
            out.status_code = 0;
            out.error       = "Failed to open TCX.gz file on LittleFS";
            return out;
        }
        payload.clear();
        payload.reserve(req.multipart_header.size() + f.size() + req.multipart_footer.size());
        payload.append(req.multipart_header);
        uint8_t buf[1024];
        while (f.available()) {
            const size_t n = f.read(buf, sizeof(buf));
            if (n == 0) break;
            payload.append(reinterpret_cast<const char*>(buf), n);
        }
        f.close();
        payload.append(req.multipart_footer);
    }

    FrameworkSecureClient localClient;
    WiFiClient* activeClient = _sharedClient;
    if (!activeClient) {
        localClient.useDefaultCertBundle();
        localClient.setTimeout(timeout_ms / 1000u + 1u);
        activeClient = &localClient;
    }

    HTTPClient http;
    http.setTimeout(static_cast<uint16_t>(timeout_ms > 0 ? timeout_ms : 10000u));
    if (!http.begin(*activeClient, req.url.c_str())) {
        out.status_code = 0;
        out.error       = "HTTPClient begin failed";
        return out;
    }

    const std::string authHeader = "Bearer " + req.bearer_token;
    http.addHeader("Authorization", authHeader.c_str());
    http.addHeader("Content-Type", req.content_type.c_str());

    out.status_code = http.POST(
        reinterpret_cast<uint8_t*>(const_cast<char*>(payload.data())),
        payload.size());
    if (out.status_code > 0) {
        out.body = http.getString().c_str();
    } else {
        out.error = http.errorToString(out.status_code).c_str();
    }
    http.end();
    return out;
}

HttpResponse EspUploaderHttpClient::getJson(
    const std::string& url,
    const std::string& bearer_token,
    uint32_t timeout_ms) {
    HttpResponse out{};
    FrameworkSecureClient localClient;
    WiFiClient* activeClient = _sharedClient;
    if (!activeClient) {
        localClient.useDefaultCertBundle();
        localClient.setTimeout(timeout_ms / 1000u + 1u);
        activeClient = &localClient;
    }

    HTTPClient http;
    http.setTimeout(static_cast<uint16_t>(timeout_ms > 0 ? timeout_ms : 8000u));
    if (!http.begin(*activeClient, url.c_str())) {
        out.status_code = 0;
        out.error       = "HTTPClient begin failed";
        return out;
    }

    const std::string authHeader = "Bearer " + bearer_token;
    http.addHeader("Authorization", authHeader.c_str());
    http.addHeader("Accept", "application/json");

    out.status_code = http.GET();
    if (out.status_code > 0) {
        out.body = http.getString().c_str();
    } else {
        out.error = http.errorToString(out.status_code).c_str();
    }
    http.end();
    return out;
}

HttpResponse EspUploaderHttpClient::postBinaryWithBasicAuth(
    const std::string& url,
    const std::string& auth_header,
    const uint8_t* data,
    size_t data_len,
    uint32_t timeout_ms) {
    HttpResponse out{};

    FrameworkSecureClient localClient;
    WiFiClient* activeClient = _sharedClient;
    if (!activeClient) {
        localClient.useDefaultCertBundle();
        localClient.setTimeout(timeout_ms / 1000u + 1u);
        activeClient = &localClient;
    }

    HTTPClient http;
    http.setTimeout(static_cast<uint16_t>(timeout_ms > 0 ? timeout_ms : 10000u));
    if (!http.begin(*activeClient, url.c_str())) {
        out.status_code = 0;
        out.error       = "HTTPClient begin failed";
        return out;
    }

    http.addHeader("Authorization", auth_header.c_str());
    http.addHeader("Content-Type", "application/octet-stream");

    out.status_code = http.POST(const_cast<uint8_t*>(data), data_len);
    if (out.status_code > 0) {
        out.body = http.getString().c_str();
    } else {
        out.error = http.errorToString(out.status_code).c_str();
    }
    http.end();
    return out;
}

} // namespace echenon

#endif // ESP_PLATFORM
