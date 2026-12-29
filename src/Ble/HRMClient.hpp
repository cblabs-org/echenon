#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Ble/HRMClient.hpp
 * Description: BLE central-role Heart Rate Monitor client provider (0x180D/0x2A37/0x2A38/0x2A19) publishing to EventBus.
 *
 * Exported Classes:
 * - HRMClient: Central-role BLE Heart Rate Monitor client provider
 *
 *   Lifecycle:
 *   - HRMClient() / ~HRMClient():       Default lifecycle
 *
 *   Own Public API:
 *   - setEventBus():                    Attach EventBus for HrSample publishing
 *   - getBpm() / getHeartRateBpm():     Return most recent heart rate (BPM)
 *   - getContactState():                Return current strap contact state
 *   - getBatteryPct():                  Return last reported battery percentage
 *   - getBodySensorLocation():          Return Bluetooth SIG Body Sensor Location byte
 *
 *   IBLEClientProvider:
 *   - getProviderId():                  Return unique client provider ID ("hr_client")
 *   - getDeviceTypeLabel():             Return display label ("Heart Rate Monitor")
 *   - getTargetServiceUUIDs():          Scan for 0x180D Heart Rate Service
 *   - getSubscriptions():               Subscribe to 0x2A37 (required) and 0x2A19 (optional)
 *   - onConnected():                    Mark active and seed stale-heartbeat timer
 *   - onNotification():                 Parse 0x2A37/0x2A19 payloads and publish HrSample
 *   - onDisconnected():                 Transition to DISCONNECTED and publish zero BPM
 *   - onClientReadyWorker():            Read Body Sensor Location (0x2A38)
 *
 *   ITickable:
 *   - tick():                           Enforce 10 s stale-heartbeat timeout
 *   - getTickName():                    Return module name for diagnostics ("HRMClient")
 */

#ifdef WITH_BLE

#include "BLEManager/IBLEClientProvider.hpp"
#include "AppFoundation.h"
#include "BleCodecs/HREvents.hpp"
#include "BleCodecs/HRParsing.hpp"
#include <cstdint>
#include <cstddef>

class EventBus;
class NimBLEClient;

namespace echenon {

/**
 * @brief Central-role client provider for Bluetooth Low Energy Heart Rate straps.
 *
 * Implements IBLEClientProvider to manage connection, subscriptions (0x180D/0x2A37
 * HR Measurement and 0x180F/0x2A19 Battery Level), and reads Body Sensor Location (0x2A38).
 * Implements ITickable for a 10 s stale-heartbeat timeout.
 * Publishes HrSample events to the EventBus on topic "echenon.hr".
 */
class HRMClient : public IBLEClientProvider, public ITickable {
public:
    /** @brief Default constructor. */
    HRMClient() = default;
    /** @brief Default destructor. */
    ~HRMClient() override = default;

    /** @brief Return unique BLE client provider identifier ("hr_client"). */
    const char* getProviderId() const override { return "hr_client"; }
    /** @brief Return human-readable device type label. */
    const char* getDeviceTypeLabel() const override { return "Heart Rate Monitor"; }

    /** @brief Populate target BLE service UUIDs to scan for (0x180D Heart Rate Service). */
    size_t getTargetServiceUUIDs(uint16_t* out, size_t max) const override;
    /** @brief Populate characteristic subscriptions (0x2A37 HR Measurement required, 0x2A19 Battery optional). */
    size_t getSubscriptions(BLESubscriptionSpec* out, size_t max) const override;

    /** @brief Handle BLE peer connection establishment. */
    void onConnected(const BLEStoredDevice& device) override;
    /** @brief Decode incoming 0x2A37 HR or 0x2A19 Battery notifications and publish to EventBus. */
    void onNotification(const BLENotification& notification) override;
    /** @brief Mark strap disconnected and publish zeroed HR sample to EventBus. */
    void onDisconnected(BLEDisconnectReason reason) override;
    /** @brief Read Body Sensor Location (0x2A38) from BLE worker task once client services are ready. */
    void onClientReadyWorker(NimBLEClient& client) override;

    /** @brief Enforce 10 s stale-heartbeat timeout and transition to NO_CONTACT on expiry. */
    void tick(uint32_t currentMillis) override;
    /** @brief Return static module name for ITickable diagnostics. */
    const char* getTickName() const override { return "HRMClient"; }

    /** @brief Attach the framework EventBus for publishing HrSample events. */
    void setEventBus(EventBus* bus) { _bus = bus; }

    // Accessors for portal / MCP
    /** @brief Return most recent heart rate in BPM (0 when disconnected or no contact). */
    uint8_t getBpm() const { return _lastBpm; }
    /** @brief Alias for getBpm() returning the most recent heart rate in BPM. */
    uint8_t getHeartRateBpm() const { return _lastBpm; }
    /** @brief Return current strap contact state. */
    echenon::HRContactState getContactState() const { return _contactState; }
    /** @brief Return last reported strap battery percentage (0-100). */
    uint8_t getBatteryPct() const { return _batteryPct; }
    /** @brief Return Bluetooth SIG Body Sensor Location byte (0x00 = Other). */
    uint8_t getBodySensorLocation() const { return _bodySensorLocation; }

private:
    void publishHr(uint8_t bpm, echenon::HRContactState state, uint32_t receivedAtMs);

    EventBus*               _bus = nullptr;

    uint8_t                 _lastBpm = 0;
    echenon::HRContactState _contactState = echenon::HRContactState::UNKNOWN;
    uint8_t                 _batteryPct = 0;
    uint8_t                 _bodySensorLocation = 0;
    uint32_t                _lastValidHrMs = 0;
    float                   _lastRrMs = 0.0f;

    static constexpr size_t kRingSize = 4; // Ring buffer capacity for published HrSample events
    echenon::HrSample       _sampleRing[kRingSize] = {};
    size_t                  _ringHead = 0;
};

} // namespace echenon

#endif // WITH_BLE
