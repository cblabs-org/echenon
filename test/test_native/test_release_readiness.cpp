/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: test/test_native/test_release_readiness.cpp
 * Description: Native regression tests for offline-capable PreconditionRole::Operational lifecycle (#345) and #346 header branding API contracts.
 */

/// @file test_release_readiness.cpp
/// @brief Native regression tests for #345 PreconditionEngine offline lifecycle and #346 WebServerManager branding contract.

#include <gtest/gtest.h>
#include <type_traits>

#include "modules/PreconditionEngine/PreconditionEngine.hpp"
#include "modules/PreconditionEngine/PreconditionEngine.cpp"
#include "interfaces/IWebContributor.hpp"
#include "types/AppState.hpp"
#include "echenon/SessionOverlay.h"

namespace {

struct MockWifiState {
    bool connected = false;
    Cause offlineCause = Cause::Connecting;
};

PreconditionStatus evalMockWifi(void* ctx) {
    const auto* st = static_cast<const MockWifiState*>(ctx);
    if (st->connected) {
        return {true, Cause::Met};
    }
    return {false, st->offlineCause};
}

PreconditionStatus evalMockTimeSync(void* ctx) {
    const auto* synced = static_cast<const bool*>(ctx);
    return *synced ? PreconditionStatus{true, Cause::Met}
                   : PreconditionStatus{false, Cause::Unreachable};
}

} // namespace

// =============================================================================
// 1. #345 Offline-Capable PreconditionRole::Operational vs Both/Startup
// =============================================================================

TEST(ReleaseReadinessTest, OperationalWifiAllowsOfflineStartupAndBindsOperationalDependents) {
    PreconditionEngine engine;
    MockWifiState wifi{false, Cause::Connecting};
    bool ntpSynced = true;

    const Edge timeEdges[] = {{PreconditionNames::WIFI_STATION, EdgeKind::BindsTo}};

    engine.add(PreconditionNames::WIFI_STATION,
               PreconditionRole::Operational,
               evalMockWifi,
               nullptr,
               &wifi);
    engine.add(PreconditionNames::TIME_SYNC,
               PreconditionRole::Operational,
               evalMockTimeSync,
               nullptr,
               &ntpSynced,
               timeEdges,
               1);

    ASSERT_TRUE(engine.resolveEdges());
    engine.tick(1000u);

    // Offline WiFi with Operational role must NOT block startup (AppState::Running).
    EXPECT_TRUE(engine.allStartupMet());

    const PreconditionState* wifiState = engine.getStateByName(PreconditionNames::WIFI_STATION);
    ASSERT_NE(wifiState, nullptr);
    EXPECT_EQ(wifiState->role, PreconditionRole::Operational);
    EXPECT_FALSE(wifiState->rawStatus.met);
    EXPECT_FALSE(wifiState->dampedStatus.met);
    EXPECT_FALSE(wifiState->everMet);

    // Dependent Operational edge observes DependencyUnmet while WiFi is offline.
    const PreconditionState* timeState = engine.getStateByName(PreconditionNames::TIME_SYNC);
    ASSERT_NE(timeState, nullptr);
    EXPECT_FALSE(timeState->rawStatus.met);
    EXPECT_EQ(timeState->rawStatus.cause, Cause::DependencyUnmet);

    // Coming online satisfies both without altering startup readiness.
    wifi.connected = true;
    engine.tick(2000u);
    EXPECT_TRUE(engine.allStartupMet());
    EXPECT_TRUE(wifiState->dampedStatus.met);
    EXPECT_TRUE(wifiState->everMet);
    EXPECT_TRUE(timeState->dampedStatus.met);
}

TEST(ReleaseReadinessTest, OperationalWifiRemainsNonBlockingAfterFlapSuppression) {
    PreconditionEngine engine;
    MockWifiState wifi{true, Cause::Unreachable};

    engine.add(PreconditionNames::WIFI_STATION,
               PreconditionRole::Operational,
               evalMockWifi,
               nullptr,
               &wifi);

    ASSERT_TRUE(engine.resolveEdges());

    // Initial connection establishes everMet = true.
    engine.tick(1000u);
    const PreconditionState* wifiState = engine.getStateByName(PreconditionNames::WIFI_STATION);
    ASSERT_NE(wifiState, nullptr);
    EXPECT_TRUE(wifiState->everMet);
    EXPECT_FALSE(wifiState->suppressed);
    EXPECT_TRUE(engine.allStartupMet());

    // Sustained router outage exceeds default suppressThreshold (2000 at 10/s -> >200s).
    wifi.connected = false;
    engine.tick(2000u);
    engine.tick(250000u);

    EXPECT_TRUE(wifiState->suppressed);
    EXPECT_FALSE(wifiState->dampedStatus.met);
    // Critical #345 invariant: Operational suppression must keep allStartupMet() == true.
    EXPECT_TRUE(engine.allStartupMet());

    // Even before damping clears on reconnect, startup remains unblocked.
    wifi.connected = true;
    engine.tick(251000u);
    EXPECT_TRUE(wifiState->rawStatus.met);
    EXPECT_TRUE(wifiState->suppressed);
    EXPECT_FALSE(wifiState->dampedStatus.met);
    EXPECT_TRUE(engine.allStartupMet());
}

TEST(ReleaseReadinessTest, BothAndStartupRolesBlockOfflineAndBothRegressesOnSuppression) {
    // 1. PreconditionRole::Both blocks offline boot and regresses when suppressed.
    {
        PreconditionEngine engine;
        MockWifiState wifi{false, Cause::Unreachable};

        engine.add(PreconditionNames::WIFI_STATION,
                   PreconditionRole::Both,
                   evalMockWifi,
                   nullptr,
                   &wifi);
        ASSERT_TRUE(engine.resolveEdges());

        engine.tick(1000u);
        EXPECT_FALSE(engine.allStartupMet());

        wifi.connected = true;
        engine.tick(2000u);
        EXPECT_TRUE(engine.allStartupMet());

        wifi.connected = false;
        engine.tick(3000u);
        engine.tick(250000u);
        const PreconditionState* wifiState = engine.getStateByName(PreconditionNames::WIFI_STATION);
        ASSERT_NE(wifiState, nullptr);
        EXPECT_TRUE(wifiState->suppressed);
        EXPECT_FALSE(wifiState->dampedStatus.met);
        EXPECT_FALSE(engine.allStartupMet());

        // Reconnect while damped stays blocked until explicit retry or decay.
        wifi.connected = true;
        engine.tick(251000u);
        EXPECT_FALSE(engine.allStartupMet());

        engine.requestRetry(PreconditionNames::WIFI_STATION);
        engine.tick(252000u);
        EXPECT_FALSE(wifiState->suppressed);
        EXPECT_TRUE(engine.allStartupMet());
    }

    // 2. PreconditionRole::Startup blocks offline boot until met.
    {
        PreconditionEngine engine;
        MockWifiState wifi{false, Cause::NotConfigured};

        engine.add(PreconditionNames::WIFI_STATION,
                   PreconditionRole::Startup,
                   evalMockWifi,
                   nullptr,
                   &wifi);
        ASSERT_TRUE(engine.resolveEdges());

        engine.tick(1000u);
        EXPECT_FALSE(engine.allStartupMet());

        wifi.connected = true;
        engine.tick(2000u);
        EXPECT_TRUE(engine.allStartupMet());
    }
}

// =============================================================================
// 2. #345 / #346 Header Contract & SessionOverlay Contributor Baseline
// =============================================================================

TEST(ReleaseReadinessTest, HeaderContractsAndSessionOverlayDefaultsHold) {
    static_assert(static_cast<uint8_t>(PreconditionRole::Operational) == 0u,
                  "PreconditionRole::Operational must remain default (0)");
    static_assert(static_cast<uint8_t>(AppState::Configuring) == 1u &&
                  static_cast<uint8_t>(AppState::Running) == 2u,
                  "AppState bidirectional lifecycle enum values must hold");

    echenon::SessionOverlay overlay;
    const IWebContributor& contributor = overlay;
    EXPECT_EQ(contributor.getApiPrefix(), nullptr);
    EXPECT_EQ(contributor.getMaxPostBody(), 4096u);
    EXPECT_EQ(contributor.getUploadPath(), nullptr);
    EXPECT_EQ(contributor.getMaxUploadSize(), 0u);
}
