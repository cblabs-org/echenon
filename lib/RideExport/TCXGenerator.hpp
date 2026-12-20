#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: lib/RideExport/TCXGenerator.hpp
 * Description: Streaming 1 Hz Training Center Database v2 (.tcx and .tcx.gz) generator with 4 KB scratch buffer and RFC 1952 gzip encoder (SPEC.md §7.5, §9.4–§9.5).
 *
 * Exported Functions/Classes:
 * - WriteChunkFn:                         Transient chunk sink callback alias
 * - DeadlineCheckFn:                      Transient deadline budget predicate alias
 * - TCXGenerator:                         Streaming TCX v2 XML and RFC 1952 gzip generator
 *   - formatIso8601Utc():                 Format Unix epoch seconds as ISO-8601 UTC
 *   - computeTrackpointSpeedMps():        Compute virtual flat-road speed (m/s) for a RideRecord
 *   - computeCrc32():                     Compute IEEE 802.3 CRC32 checksum
 *   - generateTcx():                      Stream uncompressed .tcx XML via 4 KB scratch buffer
 *   - generateTcxFromStore():             Load a ride from RideStore and stream .tcx XML
 *   - generateTcxGz():                    Stream RFC 1952 gzip-compressed .tcx.gz
 *   - generateTcxGzFromStore():           Load a ride from RideStore and stream .tcx.gz
 *   - generateTcxGzToFile():              Stream a ride's .tcx.gz directly to IRideFileSystem
 *   - compressGzip():                     Compress bytes into RFC 1952 gzip stream
 *   - decompressGzip():                   Decompress RFC 1952 .tcx.gz and verify CRC32/ISIZE
 */

#include "PowerModel/PowerEngine.hpp"
#include "RideExport/RideStore.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace echenon {

/// Callback invoked to emit a chunk of output bytes (uncompressed XML or .tcx.gz).
/// Return true to continue streaming, or false to abort generation immediately.
// GRAVE-05: Transient stack-scoped parameter only (never stored on heap/member, zero tick-path allocation); supports native test spies.
using WriteChunkFn = std::function<bool(const uint8_t* data, size_t len)>;

/// Callback invoked periodically to check whether the caller's execution budget
/// (e.g. DataManager 15 s DeadlineToken) still has time remaining.
/// Return true while time remains, or false when the deadline has expired.
/// An empty/null DeadlineCheckFn is treated as never expired.
// GRAVE-05: Transient stack-scoped parameter only (never stored on heap/member, zero tick-path allocation); wraps DeadlineToken or native test spies.
using DeadlineCheckFn = std::function<bool()>;

/**
 * @brief Streaming Training Center Database v2 (.tcx / .tcx.gz) generator
 *        using bounded 4 KB PSRAM/stack buffers and RFC 1952 gzip compression.
 */
class TCXGenerator {
public:
    static constexpr size_t SCRATCH_BUFFER_SIZE = 4096; // Maximum formatting/compression scratch buffer size (4 KB)

    static constexpr uint16_t DEADLINE_CHECK_INTERVAL_RECORDS = 32; // 1 Hz records between periodic deadline checks

    /** @brief Format a Unix epoch timestamp (seconds) as ISO-8601 UTC ("YYYY-MM-DDTHH:MM:SSZ"). */
    static void formatIso8601Utc(uint32_t epoch_s, char* out_buf, size_t out_len);
    /** @brief Return a Unix epoch timestamp formatted as an ISO-8601 UTC std::string. */
    static std::string formatIso8601Utc(uint32_t epoch_s);

    /**
     * @brief Compute virtual flat-road speed (m/s) for a 1 Hz RideRecord.
     *
     * Uses PowerEngine::computeVirtualSpeedKph(P) / 3.6f (0.245 v^3 + 3.53 v = P)
     * and enforces 0.00 m/s during active coasting (cadence_rpm == 0).
     */
    static float computeTrackpointSpeedMps(const RideRecord& record);

    /** @brief Compute standard IEEE 802.3 CRC32 (RFC 1952 gzip trailer checksum). */
    static uint32_t computeCrc32(const uint8_t* data, size_t len, uint32_t initial_crc = 0);

    /** @brief Stream uncompressed Training Center Database v2 XML (.tcx) through a bounded 4 KB scratch buffer. */
    static bool generateTcx(
        const RideSummary& summary,
        const RideRecord* records,
        size_t record_count,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr);

    /** @brief Convenience std::vector overload for generateTcx(). */
    static bool generateTcx(
        const RideSummary& summary,
        const std::vector<RideRecord>& records,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr) {
        return generateTcx(
            summary,
            records.empty() ? nullptr : records.data(),
            records.size(),
            write_chunk,
            check_deadline);
    }

    /** @brief Load a ride from RideStore and stream uncompressed .tcx XML into write_chunk. */
    static bool generateTcxFromStore(
        const RideStore& store,
        uint32_t session_id,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr);

    /**
     * @brief Stream RFC 1952 gzip-compressed Training Center Database v2 (.tcx.gz).
     *
     * Emits a 10-byte gzip header, RFC 1951 raw DEFLATE stream, and CRC32 + ISIZE
     * trailer through bounded 4 KB buffers into write_chunk.
     */
    static bool generateTcxGz(
        const RideSummary& summary,
        const RideRecord* records,
        size_t record_count,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr);

    /** @brief Convenience std::vector overload for generateTcxGz(). */
    static bool generateTcxGz(
        const RideSummary& summary,
        const std::vector<RideRecord>& records,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr) {
        return generateTcxGz(
            summary,
            records.empty() ? nullptr : records.data(),
            records.size(),
            write_chunk,
            check_deadline);
    }

    /** @brief Load a ride from RideStore and stream gzip-compressed .tcx.gz into write_chunk. */
    static bool generateTcxGzFromStore(
        const RideStore& store,
        uint32_t session_id,
        const WriteChunkFn& write_chunk,
        const DeadlineCheckFn& check_deadline = nullptr);

    /** @brief Stream a ride's .tcx.gz directly into an IRideFileSystem file. */
    static bool generateTcxGzToFile(
        const RideSummary& summary,
        const RideRecord* records,
        size_t record_count,
        IRideFileSystem& fs,
        const std::string& out_path,
        const DeadlineCheckFn& check_deadline = nullptr);

    /**
     * @brief Load a stored (or active) session from RideStore and stream its .tcx.gz to out_path.
     *
     * Defaults to RideStore::getRideTcxGzPath(session_id) when out_path is empty.
     */
    static bool generateTcxGzToFile(
        RideStore& store,
        uint32_t session_id,
        const std::string& out_path = "",
        const DeadlineCheckFn& check_deadline = nullptr);

    /**
     * @brief Compress arbitrary data into an RFC 1952 gzip stream.
     *
     * Uses the PSRAM-allocated streaming encoder (RFC 1951 fixed-Huffman/LZ77 + CRC32 + ISIZE trailer).
     */
    static bool compressGzip(
        const uint8_t* data,
        size_t len,
        std::vector<uint8_t>& out_compressed,
        const DeadlineCheckFn& check_deadline = nullptr);

    /**
     * @brief Decompress an RFC 1952 .tcx.gz stream and verify its CRC32 and ISIZE trailer.
     *
     * Supports RFC 1951 stored and fixed-Huffman blocks.
     */
    static bool decompressGzip(
        const uint8_t* gz_data,
        size_t gz_len,
        std::vector<uint8_t>& out_uncompressed);
};

} // namespace echenon
