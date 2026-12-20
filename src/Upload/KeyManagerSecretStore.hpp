#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/KeyManagerSecretStore.hpp
 * Description: Shared KeyManager-backed ISecretStore adapter parameterized by key prefix.
 *
 * Exported Functions/Classes:
 * - KeyManagerSecretStore: KeyManager-backed ISecretStore adapter parameterized by key prefix
 *
 *   ISecretStore:
 *   - putSecret():      Persist secret value under prefix-qualified key
 *   - getSecret():      Retrieve secret value by prefix-qualified key
 *   - deleteSecret():   Delete secret entry by prefix-qualified key
 *
 *   Own Public API:
 *   - KeyManagerSecretStore(): Construct adapter with namespace prefix and optional KeyManager
 *   - setKeyManager():         Attach or replace framework KeyManager pointer
 *   - getKeyManager():         Return attached KeyManager pointer
 *   - getPrefix():             Return configured key namespace prefix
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
    /** @brief Construct a KeyManager-backed secret store using the given namespace prefix. */
    explicit KeyManagerSecretStore(const char* prefix = "", KeyManager* keyManager = nullptr);

    /** @brief Attach or replace the backing framework KeyManager pointer. */
    void setKeyManager(KeyManager* keyManager) { _keyManager = keyManager; }
    /** @brief Return the currently attached KeyManager pointer. */
    KeyManager* getKeyManager() const { return _keyManager; }
    /** @brief Return the configured key prefix (e.g. "strava."). */
    const char* getPrefix() const { return _prefix; }

    /** @brief Persist a secret value under the prefix-qualified key in KeyManager. */
    bool putSecret(const std::string& key, const std::string& value) override;
    /** @brief Retrieve a secret value for the prefix-qualified key from KeyManager. */
    std::string getSecret(const std::string& key) const override;
    /** @brief Delete the prefix-qualified secret entry from KeyManager. */
    bool deleteSecret(const std::string& key) override;

private:
    std::string qualifyKey(const std::string& key) const;

    const char* _prefix     = "";
    KeyManager* _keyManager = nullptr;
};

} // namespace echenon
