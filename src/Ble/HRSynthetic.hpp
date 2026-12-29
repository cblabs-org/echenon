#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Ble/HRSynthetic.hpp
 * Description: Synthetic 1 Hz sine-wave heart rate generator (60-120 BPM) for diagnostic builds without a BLE strap.
 *
 * Exported Classes:
 * - HRSynthetic: Diagnostic synthetic 1 Hz heart rate publisher
 *
 *   Lifecycle:
 *   - HRSynthetic() / ~HRSynthetic(): Default lifecycle
 *
 *   Own Public API:
 *   - setEventBus():                  Attach EventBus for synthetic HrSample publishing
 *
 *   ITickable:
 *   - tick():                         Publish 60-120 BPM sine-wave HrSample at 1 Hz
 *   - getTickName():                  Return module name for diagnostics ("HRSynthetic")
 */

#ifdef WITH_HR_SYNTHETIC

#include "AppFoundation.h"
#include "BleCodecs/HREvents.hpp"
#include <cstddef>

class EventBus;

namespace echenon {

/**
 * @brief Diagnostic synthetic heart rate publisher (60-120 BPM sine wave, 10 s period).
 *
 * Publishes HrSample events to EventBus at 1 Hz when WITH_HR_SYNTHETIC is enabled.
 */
class HRSynthetic : public ITickable {
public:
    /** @brief Default constructor. */
    HRSynthetic() = default;
    /** @brief Default destructor. */
    ~HRSynthetic() override = default;

    /** @brief Attach the framework EventBus used to publish synthetic HrSample events. */
    void setEventBus(EventBus* bus) { _bus = bus; }

    /** @brief Publish a synthetic 60-120 BPM HrSample on HR_TOPIC at 1 Hz. */
    void tick(uint32_t currentMillis) override;
    /** @brief Return static module name for ITickable diagnostics. */
    const char* getTickName() const override { return "HRSynthetic"; }

private:
    EventBus* _bus = nullptr;
    uint32_t  _lastPublishMs = 0;
    HrSample  _sampleRing[4] = {};
    size_t    _ringHead = 0;
};

} // namespace echenon

#endif // WITH_HR_SYNTHETIC
