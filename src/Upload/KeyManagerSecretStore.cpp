/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Upload/KeyManagerSecretStore.cpp
 * Description: ESP32 KeyManager-backed ISecretStore implementation shared by cloud uploaders.
 *
 * Exported Functions/Classes:
 * - KeyManagerSecretStore: Implements prefix-qualified secret storage on ESP32 KeyManager
 *
 *   ISecretStore:
 *   - putSecret():      Persist secret under qualified key
 *   - getSecret():      Fetch secret by qualified key
 *   - deleteSecret():   Remove secret by qualified key
 *
 *   Own Public API:
 *   - KeyManagerSecretStore(): Store namespace prefix and KeyManager pointer
 */

#include "Upload/KeyManagerSecretStore.hpp"

#if defined(ESP_PLATFORM)

#include "modules/KeyManager/KeyManager.hpp"

#include <cstring>

namespace echenon {

KeyManagerSecretStore::KeyManagerSecretStore(const char* prefix, KeyManager* keyManager)
    : _prefix(prefix ? prefix : "")
    , _keyManager(keyManager) {}

std::string KeyManagerSecretStore::qualifyKey(const std::string& key) const {
    const size_t prefixLen = std::strlen(_prefix);
    if (prefixLen > 0 && key.rfind(_prefix, 0) == 0) {
        return key;
    }
    return std::string(_prefix) + key;
}

bool KeyManagerSecretStore::putSecret(const std::string& key, const std::string& value) {
    if (!_keyManager || key.empty() || value.empty()) return false;
    const std::string qualified = qualifyKey(key);
    return _keyManager->addKey(qualified.c_str(), value.c_str(), "Echenon", true, false);
}

std::string KeyManagerSecretStore::getSecret(const std::string& key) const {
    if (!_keyManager || key.empty()) return {};
    const std::string qualified = qualifyKey(key);
    return _keyManager->getKeyById(qualified.c_str());
}

bool KeyManagerSecretStore::deleteSecret(const std::string& key) {
    if (!_keyManager || key.empty()) return false;
    const std::string qualified = qualifyKey(key);
    return _keyManager->deleteKey(qualified.c_str());
}

} // namespace echenon

#endif // ESP_PLATFORM
