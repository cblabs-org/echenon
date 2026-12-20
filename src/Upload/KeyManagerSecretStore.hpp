#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/KeyManagerSecretStore.hpp
 * Description: Shared KeyManager-backed ISecretStore adapter parameterized by key prefix.
 */

#include "UploadCore/UploadTransport.hpp"

#include <string>

class KeyManager;

namespace echenon {

/**
 * @brief ISecretStore implementation backed by the framework KeyManager on ESP32.
 *
 * Each uploader owns its own instance configured with a distinct key prefix
 * (e.g. "strava.", "intervals.", "wahoo.").
 */
class KeyManagerSecretStore : public ISecretStore {
public:
    /// Construct a KeyManager-backed secret store using the given namespace prefix.
    explicit KeyManagerSecretStore(const char* prefix = "", KeyManager* keyManager = nullptr);

    /// Attach or replace the backing framework KeyManager pointer.
    void setKeyManager(KeyManager* keyManager) { _keyManager = keyManager; }
    /// Return the currently attached KeyManager pointer.
    KeyManager* getKeyManager() const { return _keyManager; }
    /// Return the configured key prefix (e.g. "strava.").
    const char* getPrefix() const { return _prefix; }

    bool putSecret(const std::string& key, const std::string& value) override;
    std::string getSecret(const std::string& key) const override;
    bool deleteSecret(const std::string& key) override;

private:
    std::string qualifyKey(const std::string& key) const;

    const char* _prefix     = "";
    KeyManager* _keyManager = nullptr;
};

} // namespace echenon
