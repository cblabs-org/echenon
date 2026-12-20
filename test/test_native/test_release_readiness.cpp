/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: test/test_native/test_release_readiness.cpp
 * Description: Native regression tests for offline-capable PreconditionRole::Operational lifecycle (#345) and #346 header branding API contracts.
 */

/// @file test_release_readiness.cpp
/// @brief Native regression tests for #345 PreconditionEngine offline lifecycle and #346 WebServerManager branding contract.

#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "modules/PreconditionEngine/PreconditionEngine.hpp"
#include "modules/PreconditionEngine/PreconditionEngine.cpp"
#include "interfaces/IWebContributor.hpp"
#include "types/AppState.hpp"
#include "Session/SessionRoutes.hpp"
#include "Upload/UploadRoutes.hpp"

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

std::filesystem::path resolveRepoRoot() {
    std::filesystem::path candidate =
        std::filesystem::absolute(std::filesystem::path(__FILE__))
            .parent_path()
            .parent_path()
            .parent_path();
    if (std::filesystem::exists(candidate / "platformio.ini")) {
        return candidate;
    }
    return std::filesystem::path(".");
}

std::string readTextFile(const std::filesystem::path& path) {
    std::ifstream ifs(path, std::ios::in | std::ios::binary);
    EXPECT_TRUE(ifs.is_open()) << "Failed to open file: " << path.string();
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

size_t countOccurrences(const std::string& haystack, const std::string& needle) {
    size_t count = 0;
    size_t pos = 0;
    while ((pos = haystack.find(needle, pos)) != std::string::npos) {
        ++count;
        pos += needle.size();
    }
    return count;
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
// 2. #345 / #346 Header Contract & SessionRoutes/UploadRoutes Contributor Baseline
// =============================================================================

TEST(ReleaseReadinessTest, HeaderContractsAndRouteContributorDefaultsHold) {
    static_assert(static_cast<uint8_t>(PreconditionRole::Operational) == 0u,
                  "PreconditionRole::Operational must remain default (0)");
    static_assert(static_cast<uint8_t>(AppState::Configuring) == 1u &&
                  static_cast<uint8_t>(AppState::Running) == 2u,
                  "AppState bidirectional lifecycle enum values must hold");

    echenon::SessionRoutes sessionRoutes;
    const IWebContributor& sessionContributor = sessionRoutes;
    EXPECT_EQ(sessionContributor.getApiPrefix(), nullptr);
    EXPECT_EQ(sessionContributor.getMaxPostBody(), 4096u);
    EXPECT_EQ(sessionContributor.getUploadPath(), nullptr);
    EXPECT_EQ(sessionContributor.getMaxUploadSize(), 0u);

    echenon::UploadRoutes uploadRoutes;
    const IWebContributor& uploadContributor = uploadRoutes;
    EXPECT_EQ(uploadContributor.getApiPrefix(), nullptr);
    EXPECT_EQ(uploadContributor.getMaxPostBody(), 4096u);
    EXPECT_EQ(uploadContributor.getUploadPath(), nullptr);
    EXPECT_EQ(uploadContributor.getMaxUploadSize(), 0u);
}

// =============================================================================
// 3. PR-25 Clean-Clone Portal Assets, mDNS, sdkconfig & D6 Token Invariants
// =============================================================================

TEST(ReleaseReadinessTest, Pr25CleanCloneAndP0InvariantsHold) {
    namespace fs = std::filesystem;
    const fs::path root = resolveRepoRoot();
    ASSERT_TRUE(fs::exists(root / "platformio.ini"))
        << "Could not locate repository root from " << __FILE__;

    // 1. SessionRoutes.cpp & UploadRoutes.cpp: unconditional generated .hpp includes, no .h shims,
    //    and exact single route registration for intervals_settings.js / wahoo_settings.js.
    {
        const std::regex hShimRe(R"(include/portal_assets/[^"]+\.h")");

        const std::string sessionSrc = readTextFile(root / "src/Session/SessionRoutes.cpp");
        EXPECT_EQ(sessionSrc.find("__has_include(\"include/portal_assets/"), std::string::npos)
            << "SessionRoutes.cpp must not guard portal assets with __has_include";
        EXPECT_FALSE(std::regex_search(sessionSrc, hShimRe))
            << "SessionRoutes.cpp must not include legacy .h portal asset shims";
        EXPECT_NE(sessionSrc.find("#include \"include/portal_assets/session_js.hpp\""), std::string::npos);

        const std::string uploadSrc = readTextFile(root / "src/Upload/UploadRoutes.cpp");
        EXPECT_EQ(uploadSrc.find("__has_include(\"include/portal_assets/"), std::string::npos)
            << "UploadRoutes.cpp must not guard portal assets with __has_include";
        EXPECT_FALSE(std::regex_search(uploadSrc, hShimRe))
            << "UploadRoutes.cpp must not include legacy .h portal asset shims";
        EXPECT_NE(uploadSrc.find("#include \"include/portal_assets/upload_settings_js.hpp\""), std::string::npos);
        EXPECT_NE(uploadSrc.find("#include \"include/portal_assets/intervals_settings_js.hpp\""), std::string::npos);
        EXPECT_NE(uploadSrc.find("#include \"include/portal_assets/wahoo_settings_js.hpp\""), std::string::npos);

        EXPECT_EQ(countOccurrences(uploadSrc, "server.on(\"/intervals_settings.js\""), 1u);
        EXPECT_EQ(countOccurrences(uploadSrc, "server.on(\"/wahoo_settings.js\""), 1u);
    }

    // 2. Decomposed Echenon modules and main.cpp: no duplicate mDNS responder.
    {
        const std::vector<fs::path> mdnsCheckFiles = {
            root / "src/Calibration/CalibrationModule.cpp",
            root / "src/Sensors/BikeSensorModule.cpp",
            root / "src/Telemetry/LiveFeed.cpp",
            root / "src/main.cpp",
        };
        for (const auto& path : mdnsCheckFiles) {
            const std::string src = readTextFile(path);
            EXPECT_EQ(src.find("<ESPmDNS.h>"), std::string::npos) << path.string();
            EXPECT_EQ(src.find("MDNS.begin("), std::string::npos) << path.string();
        }
    }

    // 3. LiveFeed.hpp: no #undef HEX workaround.
    {
        const std::string src = readTextFile(root / "src/Telemetry/LiveFeed.hpp");
        EXPECT_EQ(src.find("#undef HEX"), std::string::npos);
    }

    // 4. platformio.ini: no global LiveFeed force-include; chains framework/sdkconfig.defaults.
    {
        const std::string ini = readTextFile(root / "platformio.ini");
        EXPECT_EQ(ini.find("-include src/echenon/LiveFeed.h"), std::string::npos);
        EXPECT_NE(ini.find("framework/sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults"),
                  std::string::npos);
    }

    // 5. Shadowed root sdkconfig.defaults and orphaned web/diagnostics-events.html removed.
    EXPECT_FALSE(fs::exists(root / "sdkconfig.defaults"));
    EXPECT_FALSE(fs::exists(root / "web/diagnostics-events.html"));

    // 6. D6 CSS token hygiene across web/*.js and web/ride.html.
    const std::vector<std::string> forbiddenMainTokens = {
        "--border, #e0e0e0",
        "--text, #212121",
        "--bg, #fafafa",
        "--primary-alpha, rgba(33, 150, 243, 0.08)",
        "--text-inverse",
        "--bg-input",
        "--danger-bg",
        "--danger-light",
        "--success-bg",
        "--danger",
    };

    const std::regex varCallRe(R"(var\([^)]*\))");
    const std::regex bareHexRe(R"(#[0-9a-fA-F]{3,8}\b)");

    size_t jsFileCount = 0;
    bool sawRideJs = false;
    for (const auto& entry : fs::directory_iterator(root / "web")) {
        if (!entry.is_regular_file() || entry.path().extension() != ".js") {
            continue;
        }
        ++jsFileCount;
        const std::string filename = entry.path().filename().string();
        const std::string content = readTextFile(entry.path());

        // Strip flat var(...) calls (including color-mix() nested var() fallbacks)
        // before checking for bare #hex colors.
        const std::string stripped = std::regex_replace(content, varCallRe, "");
        for (std::sregex_iterator it(stripped.begin(), stripped.end(), bareHexRe), end;
             it != end; ++it) {
            const size_t afterPos = static_cast<size_t>(it->position() + it->length());
            // Skip hyphenated CSS #id selectors (e.g. #fade-out) where \b stops before '-'.
            if (afterPos < stripped.size() && stripped[afterPos] == '-') {
                continue;
            }
            ADD_FAILURE() << "Bare #hex color '" << it->str() << "' found in web/" << filename;
        }

        if (filename == "ride.js") {
            sawRideJs = true;
            continue;
        }
        for (const auto& token : forbiddenMainTokens) {
            EXPECT_EQ(content.find(token), std::string::npos)
                << "Forbidden token/fallback '" << token << "' found in web/" << filename;
        }
    }
    EXPECT_GT(jsFileCount, 0u);
    EXPECT_TRUE(sawRideJs);

    {
        const std::string rideHtml = readTextFile(root / "web/ride.html");
        EXPECT_EQ(rideHtml.find("--danger:"), std::string::npos);
        EXPECT_EQ(rideHtml.find("var(--danger)"), std::string::npos);
        EXPECT_EQ(rideHtml.find("--text-inverse"), std::string::npos);
    }
}
