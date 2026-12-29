/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: test/test_native/test_v102_alignment.cpp
 * Description: Native unit tests for framework v1.0.2-beta.1 alignment:
 *              ITickable::getTickName() overrides (#362) and header-only
 *              fail-closed SemVer.hpp API exposed via AppFoundation.h (#379).
 */

/// @file test_v102_alignment.cpp
/// @brief Native tests for ITickable::getTickName() (#362) and SemVer.hpp (#379).

#include <gtest/gtest.h>

#include "AppFoundation.h"
#include "modules/EventBus/EventBus.hpp"
#include "Sensors/BikeSensorModule.hpp"
#include "Ble/FTMSServer.hpp"
#include "RideExport/RideStore.hpp"
#include "Session/SessionManager.hpp"

// HRSynthetic.hpp only depends on AppFoundation.h, BleCodecs/HREvents.hpp, and
// <cstddef>, all of which resolve in env:native. Define WITH_HR_SYNTHETIC
// locally for the header only and immediately undefine it to avoid leaking.
#ifndef WITH_HR_SYNTHETIC
#define WITH_HR_SYNTHETIC 1
#define ECHENON_TEST_LOCAL_HR_SYNTHETIC 1
#endif
#include "Ble/HRSynthetic.hpp"
#ifdef ECHENON_TEST_LOCAL_HR_SYNTHETIC
#undef WITH_HR_SYNTHETIC
#endif

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#ifdef ECHENON_TEST_LOCAL_HR_SYNTHETIC
// src/Ble/HRSynthetic.cpp is completely guarded by #ifdef WITH_HR_SYNTHETIC
// (and includes "EventBus/EventBus.hpp", which requires -I framework/modules
// absent from env:native), so test_build_src = yes emits no symbols for it.
// Supply a test-only tick() definition solely so HRSynthetic's vtable links
// for direct const ITickable& dispatch verification.
namespace echenon {
void HRSynthetic::tick(uint32_t) {}
} // namespace echenon
#undef ECHENON_TEST_LOCAL_HR_SYNTHETIC
#endif

// NOTE: src/Ble/HRMClient.hpp cannot be #included directly in env:native even
// with a local #define WITH_BLE because line 38 pulls in
// "BLEManager/IBLEClientProvider.hpp", which requires -I framework/modules
// (not present in platformio.ini [env:native], which only passes -I framework).
// In addition, src/Ble/HRMClient.cpp is guarded by #ifdef WITH_BLE and includes
// "EventBus/EventBus.hpp" (likewise needing -I framework/modules). HRMClient's
// ITickable::getTickName() override is therefore verified by a header contract
// check below alongside direct runtime checks for the other four tickables.

namespace {

class UnnamedTickable final : public ITickable {
public:
    void tick(uint32_t) override {}
};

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
    std::ifstream ifs(path);
    EXPECT_TRUE(ifs.is_open()) << "Failed to open " << path.string();
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

FirmwareVersion makeSentinelVersion() {
    return FirmwareVersion{99u, 88u, 77u, Channel::RC, 66u};
}

void expectSameVersion(const FirmwareVersion& a, const FirmwareVersion& b) {
    EXPECT_EQ(a.major, b.major);
    EXPECT_EQ(a.minor, b.minor);
    EXPECT_EQ(a.patch, b.patch);
    EXPECT_EQ(a.channel, b.channel);
    EXPECT_EQ(a.preNum, b.preNum);
}

} // namespace

// =============================================================================
// ITickable::getTickName() Tests (#362)
// =============================================================================

TEST(V102AlignmentTest, BaseITickableGetTickNameDefaultsToNullptr) {
    UnnamedTickable unnamed;
    const ITickable& tickable = unnamed;
    EXPECT_EQ(tickable.getTickName(), nullptr);
}

TEST(V102AlignmentTest, CoreTickablesReturnExpectedNamesViaInterface) {
    echenon::BikeSensorModule bikeSensors;
    const ITickable& bikeTickable = bikeSensors;
    ASSERT_NE(bikeTickable.getTickName(), nullptr);
    EXPECT_STREQ(bikeTickable.getTickName(), "BikeSensorModule");

    EventBus bus;
    echenon::FTMSServer ftms(bus);
    const ITickable& ftmsTickable = ftms;
    ASSERT_NE(ftmsTickable.getTickName(), nullptr);
    EXPECT_STREQ(ftmsTickable.getTickName(), "FTMSServer");

    echenon::InMemoryRideFileSystem fs;
    echenon::RideStore store(&fs);
    echenon::SessionManager sessionManager(store, &bus);
    const ITickable& sessionTickable = sessionManager;
    ASSERT_NE(sessionTickable.getTickName(), nullptr);
    EXPECT_STREQ(sessionTickable.getTickName(), "SessionManager");

    echenon::HRSynthetic hrSynthetic;
    const ITickable& hrSynthTickable = hrSynthetic;
    ASSERT_NE(hrSynthTickable.getTickName(), nullptr);
    EXPECT_STREQ(hrSynthTickable.getTickName(), "HRSynthetic");
}

TEST(V102AlignmentTest, HrmClientHeaderContractDefinesGetTickNameOverride) {
    const std::filesystem::path root = resolveRepoRoot();
    const std::string header = readTextFile(root / "src/Ble/HRMClient.hpp");

    EXPECT_NE(header.find("#include \"BLEManager/IBLEClientProvider.hpp\""), std::string::npos);
    EXPECT_NE(header.find("class HRMClient : public IBLEClientProvider, public ITickable"), std::string::npos);

    const size_t guardPos = header.find("#ifdef WITH_BLE");
    const size_t overridePos = header.find("const char* getTickName() const override { return \"HRMClient\"; }");
    const size_t endGuardPos = header.rfind("#endif // WITH_BLE");
    ASSERT_NE(guardPos, std::string::npos);
    ASSERT_NE(overridePos, std::string::npos);
    ASSERT_NE(endGuardPos, std::string::npos);
    EXPECT_GT(overridePos, guardPos);
    EXPECT_LT(overridePos, endGuardPos);

    const size_t itickableDocPos = header.find(" *   ITickable:");
    const size_t getTickNameDocPos = header.find(" *   - getTickName():", itickableDocPos);
    ASSERT_NE(itickableDocPos, std::string::npos);
    EXPECT_NE(getTickNameDocPos, std::string::npos);
}

// =============================================================================
// AppFoundation.h SemVer.hpp API Tests (#379)
// =============================================================================

TEST(V102AlignmentTest, CurrentFirmwareVersionMatchesNativeBuildFlags) {
    constexpr FirmwareVersion current = currentFirmwareVersion();
    EXPECT_EQ(current.major, 0u);
    EXPECT_EQ(current.minor, 0u);
    EXPECT_EQ(current.patch, 0u);
    EXPECT_EQ(current.channel, Channel::STABLE); // VERSION_CHANNEL=3 in env:native
    EXPECT_EQ(current.preNum, 0u);
    EXPECT_STREQ(BUILD_VERSION, "0.0.0-native");

    EXPECT_FALSE(isPreRelease(current));
    EXPECT_TRUE(meetsChannelFloor(current, Channel::DEV));
    EXPECT_TRUE(meetsChannelFloor(current, Channel::BETA));
    EXPECT_TRUE(meetsChannelFloor(current, Channel::RC));
    EXPECT_TRUE(meetsChannelFloor(current, Channel::STABLE));

    char buf[32] = {};
    ASSERT_TRUE(formatVersion(current, buf, sizeof(buf)));
    EXPECT_STREQ(buf, "0.0.0");
    ASSERT_TRUE(formatVersion(current, buf, sizeof(buf), true));
    EXPECT_STREQ(buf, "v0.0.0");
}

TEST(V102AlignmentTest, SemVerChannelHelpersAndParsing) {
    EXPECT_TRUE(isValidChannel(static_cast<uint32_t>(Channel::DEV)));
    EXPECT_TRUE(isValidChannel(static_cast<uint32_t>(Channel::BETA)));
    EXPECT_TRUE(isValidChannel(static_cast<uint32_t>(Channel::RC)));
    EXPECT_TRUE(isValidChannel(static_cast<uint32_t>(Channel::STABLE)));
    EXPECT_FALSE(isValidChannel(4u));
    EXPECT_FALSE(isValidChannel(255u));

    EXPECT_STREQ(channelToString(Channel::DEV), "dev");
    EXPECT_STREQ(channelToString(Channel::BETA), "beta");
    EXPECT_STREQ(channelToString(Channel::RC), "rc");
    EXPECT_STREQ(channelToString(Channel::STABLE), "stable");
    EXPECT_EQ(channelToString(static_cast<Channel>(99)), nullptr);

    Channel ch = Channel::STABLE;
    ASSERT_TRUE(parseChannel("dev", ch));
    EXPECT_EQ(ch, Channel::DEV);
    ASSERT_TRUE(parseChannel("beta", ch));
    EXPECT_EQ(ch, Channel::BETA);
    ASSERT_TRUE(parseChannel("rc", ch));
    EXPECT_EQ(ch, Channel::RC);
    ASSERT_TRUE(parseChannel("stable", ch));
    EXPECT_EQ(ch, Channel::STABLE);

    const Channel sentinel = Channel::BETA;
    ch = sentinel;
    EXPECT_FALSE(parseChannel(nullptr, ch));
    EXPECT_FALSE(parseChannel("", ch));
    EXPECT_FALSE(parseChannel("BETA", ch));
    EXPECT_FALSE(parseChannel("alpha", ch));
    EXPECT_FALSE(parseChannel("beta ", ch));
    EXPECT_EQ(ch, sentinel);
}

TEST(V102AlignmentTest, ParseVersionTagValidAndPrecedenceOrdering) {
    FirmwareVersion dev1{}, dev2{}, beta1{}, beta10{}, rc1{}, stable{}, legacyBeta{}, upperV{}, maxVer{};

    ASSERT_TRUE(parseVersionTag("0.3.0-dev.1", dev1));
    ASSERT_TRUE(parseVersionTag("v0.3.0-dev.2", dev2));
    ASSERT_TRUE(parseVersionTag("v0.3.0-beta.1", beta1));
    ASSERT_TRUE(parseVersionTag("v0.3.0-beta.10", beta10));
    ASSERT_TRUE(parseVersionTag("v0.3.0-rc.1", rc1));
    ASSERT_TRUE(parseVersionTag("0.3.0", stable));
    ASSERT_TRUE(parseVersionTag("v0.3.0-beta", legacyBeta));
    ASSERT_TRUE(parseVersionTag("V0.3.0", upperV));
    ASSERT_TRUE(parseVersionTag("4294967295.0.4294967295-rc.4294967295", maxVer));

    expectSameVersion(dev1, FirmwareVersion{0u, 3u, 0u, Channel::DEV, 1u});
    expectSameVersion(beta10, FirmwareVersion{0u, 3u, 0u, Channel::BETA, 10u});
    expectSameVersion(legacyBeta, FirmwareVersion{0u, 3u, 0u, Channel::BETA, 0u});
    expectSameVersion(stable, upperV);
    expectSameVersion(maxVer, FirmwareVersion{UINT32_MAX, 0u, UINT32_MAX, Channel::RC, UINT32_MAX});

    EXPECT_TRUE(isPreRelease(dev1));
    EXPECT_TRUE(isPreRelease(beta1));
    EXPECT_TRUE(isPreRelease(rc1));
    EXPECT_FALSE(isPreRelease(stable));
    EXPECT_FALSE(meetsChannelFloor(dev1, Channel::BETA));
    EXPECT_TRUE(meetsChannelFloor(beta1, Channel::BETA));
    EXPECT_TRUE(meetsChannelFloor(rc1, Channel::BETA));
    EXPECT_TRUE(meetsChannelFloor(stable, Channel::RC));

    // Precedence: dev < beta < rc < stable
    EXPECT_LT(legacyBeta, beta1);
    EXPECT_LT(dev1, dev2);
    EXPECT_LT(dev2, beta1);
    EXPECT_LT(beta1, beta10);
    EXPECT_LT(beta10, rc1);
    EXPECT_LT(rc1, stable);
    EXPECT_GT(stable, rc1);
    EXPECT_LE(stable, upperV);
    EXPECT_GE(stable, upperV);
    EXPECT_EQ(stable, upperV);
    EXPECT_NE(beta1, beta10);
    EXPECT_LT(stable, maxVer);
}

TEST(V102AlignmentTest, ParseVersionTagFailsClosedWithoutMutatingOut) {
    const char* const invalidTags[] = {
        nullptr,
        "",
        "v",
        "1",
        "1.2",
        "1.2.",
        "v.1.2",
        " v1.2.3",
        "v1.2.3 ",
        "+1.2.3",
        "1.-2.3",
        "01.2.3",
        "1.02.3",
        "1.2.03",
        "1.2.3-beta.01",
        "v1.2.3-",
        "v1.2.3-alpha.1",
        "v1.2.3-stable.0",
        "v1.2.3-DEV.1",
        "v1.2.3-beta.",
        "v1.2.3-beta.1foo",
        "v1.2.3+build.1",
        "4294967296.0.0",
        "0.4294967296.0",
        "0.0.4294967296",
        "1.0.0-beta.4294967296",
    };

    const FirmwareVersion sentinel = makeSentinelVersion();
    for (const char* tag : invalidTags) {
        FirmwareVersion out = sentinel;
        EXPECT_FALSE(parseVersionTag(tag, out)) << "Expected rejection for tag: " << (tag ? tag : "<null>");
        expectSameVersion(out, sentinel);
    }
}

TEST(V102AlignmentTest, FormatVersionValidAndFailClosedCases) {
    char buf[64] = {};

    const FirmwareVersion beta{1u, 0u, 2u, Channel::BETA, 1u};
    ASSERT_TRUE(formatVersion(beta, buf, sizeof(buf)));
    EXPECT_STREQ(buf, "1.0.2-beta.1");
    ASSERT_TRUE(formatVersion(beta, buf, sizeof(buf), true));
    EXPECT_STREQ(buf, "v1.0.2-beta.1");

    // Fail-closed: null or zero-sized buffer
    EXPECT_FALSE(formatVersion(beta, nullptr, sizeof(buf)));
    EXPECT_FALSE(formatVersion(beta, buf, 0u));

    // Fail-closed: truncation clears buffer to empty string
    char tiny[8] = {'x', 'x', 'x', 'x', 'x', 'x', 'x', 'x'};
    EXPECT_FALSE(formatVersion(beta, tiny, sizeof(tiny)));
    EXPECT_EQ(tiny[0], '\0');

    // Fail-closed: invalid channel enum
    const FirmwareVersion badChannel{1u, 0u, 2u, static_cast<Channel>(9), 0u};
    EXPECT_FALSE(formatVersion(badChannel, buf, sizeof(buf)));
    EXPECT_EQ(buf[0], '\0');

    // Fail-closed: Channel::STABLE with non-zero preNum
    const FirmwareVersion badStable{1u, 0u, 2u, Channel::STABLE, 1u};
    EXPECT_FALSE(formatVersion(badStable, buf, sizeof(buf)));
    EXPECT_EQ(buf[0], '\0');
}
