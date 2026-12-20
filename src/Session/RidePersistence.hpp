#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Session/RidePersistence.hpp
 * Description: Persistent LittleFS ride storage (.ride.gz) with configurable cap and oldest-first eviction.
 *
 * Exported Functions/Classes:
 * - RidePersistence: Persistent `.ride.gz` archive manager with cap enforcement and eviction
 *   - StoredRideInfo:      Metadata summary struct for persisted archives
 *   - RidePersistence():   Bind backing IRideFileSystem reference
 *   - setEnabled():        Enable or disable persistent ride archiving
 *   - isEnabled():         Return whether persistent archiving is enabled
 *   - setCapKb():          Set persistent storage cap (clamped to [MIN_CAP_KB, MAX_CAP_KB])
 *   - getCapKb():          Return configured storage cap in KB
 *   - saveRide():          Compress and persist a ride archive with oldest-first eviction
 *   - deleteRide():        Delete persisted ride archive by session_id
 *   - loadRide():          Load and decompress ride header and 1 Hz records
 *   - getStoredRides():    Return metadata sorted oldest-first by start_epoch_s
 *   - getStoredCount():    Return number of persisted ride archives
 *   - getTotalSizeBytes(): Return total disk consumption in bytes
 *   - begin():             Scan PERSIST_DIR for existing `.ride.gz` files
 *   - clear():             Delete all stored ride archives
 */

#include "RideExport/RideStore.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace echenon {

/**
 * @brief Persistent ride archive manager storing compressed `.ride.gz` files
 *        in `/rides/persist/` with configurable storage cap and oldest-first eviction.
 */
class RidePersistence {
public:
    static constexpr uint32_t DEFAULT_CAP_KB = 512;             ///< Default persistent storage cap (KB)
    static constexpr uint32_t MIN_CAP_KB     = 64;              ///< Minimum configurable storage cap (KB)
    static constexpr uint32_t MAX_CAP_KB     = 2048;            ///< Maximum configurable storage cap (KB)
    static constexpr const char* PERSIST_DIR = "/rides/persist"; ///< LittleFS directory for persisted ride files

    /** @brief Construct RidePersistence backed by the given IRideFileSystem. */
    explicit RidePersistence(IRideFileSystem& fs);

    // --- Configuration ---
    /** @brief Enable or disable persistent ride archiving. */
    void setEnabled(bool enabled);
    /** @brief Return true if persistent ride archiving is enabled. */
    bool isEnabled() const;
    /** @brief Set persistent storage cap in KB (clamped to [MIN_CAP_KB, MAX_CAP_KB]). */
    void setCapKb(uint32_t cap_kb);
    /** @brief Return configured persistent storage cap in KB. */
    uint32_t getCapKb() const;

    // --- Persistence Operations ---
    /** @brief Compress and save a ride file, evicting oldest entries if cap would be exceeded. */
    bool saveRide(uint32_t session_id, const RideFileHeader& header,
                  const RideRecord* records, uint16_t record_count);
    /** @brief Delete a persisted ride file by session_id. */
    bool deleteRide(uint32_t session_id);
    /** @brief Load and decompress a persisted ride header and its 1 Hz records. */
    bool loadRide(uint32_t session_id,
                  RideFileHeader& out_header,
                  std::vector<RideRecord>& out_records) const;

    // --- Stored Ride Management ---
    /** @brief Metadata summary for a persisted `.ride.gz` archive on disk. */
    struct StoredRideInfo {
        uint32_t session_id;      ///< Unique session identifier
        uint32_t start_epoch_s;   ///< Session start Unix epoch (seconds)
        uint32_t file_size_bytes; ///< Compressed size on filesystem (bytes)
        uint16_t record_count;    ///< Number of 1 Hz RideRecords in archive
    };
    /** @brief Return metadata for all persisted rides sorted oldest-first by start_epoch_s. */
    const std::vector<StoredRideInfo>& getStoredRides() const;
    /** @brief Return number of persisted rides currently stored. */
    size_t getStoredCount() const;
    /** @brief Return total disk consumption of all persisted rides in bytes. */
    uint32_t getTotalSizeBytes() const;

    // --- Lifecycle ---
    /** @brief Scans PERSIST_DIR for existing .ride.gz files. */
    void begin();
    /** @brief Deletes all stored rides. */
    void clear();

private:
    bool compressAndWrite(const char* path, const uint8_t* data, size_t len);
    bool readAndDecompress(const char* path,
                           std::vector<uint8_t>& out) const;
    void evictOldest();
    void scanStoredRides();
    static std::string ridePath(uint32_t session_id);

    IRideFileSystem& _fs;
    bool             _enabled = false;
    uint32_t         _capKb   = DEFAULT_CAP_KB;
    std::vector<StoredRideInfo> _storedRides;
};

} // namespace echenon
