/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: test/test_native/test_ota_deferral_and_mcp.cpp
 * Description: Native unit tests for OTA active-ride deferral logic and flash-resident MCP tool schemas.
 */

/// @file test_ota_deferral_and_mcp.cpp
/// @brief Native unit tests for SessionManager::shouldDeferOta() and echenon::mcp_schemas literals.

#include <gtest/gtest.h>
#include <ArduinoJson.h>
#include <cmath>
#include <limits>

#include "Calibration/CalibrationModule.hpp"
#include "Session/SessionManager.hpp"
#include "modules/MCPServer/MCPToolRegistry.hpp"
#include "modules/MCPServer/MCPToolRegistry.cpp"

namespace {

void noopMcpHandler(void* /*ctx*/, JsonObject& /*params*/, JsonObject& /*result*/) {}

bool isSessionBusyForOta(echenon::SessionState state) {
    return state == echenon::SessionState::ACTIVE ||
           state == echenon::SessionState::PAUSED;
}

} // namespace

// =============================================================================
// 1. OTA Deferral Logic — Session States
// =============================================================================

TEST(OtaDeferralTest, SessionStatesControlDeferral) {
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(
        isSessionBusyForOta(echenon::SessionState::IDLE), 0.0f, 0));
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(
        isSessionBusyForOta(echenon::SessionState::ACTIVE), 0.0f, 0));
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(
        isSessionBusyForOta(echenon::SessionState::PAUSED), 0.0f, 0));
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(
        isSessionBusyForOta(echenon::SessionState::ENDED), 0.0f, 0));
}

// =============================================================================
// 2. OTA Deferral Logic — Cadence Guard (Auto-Start Delay & Edge Values)
// =============================================================================

TEST(OtaDeferralTest, CadenceThresholdAndNonFiniteHandling) {
    // Positive cadence defers even when session is IDLE (e.g. during 5s auto-start delay)
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(false, 0.5f, 0));
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(false, 85.0f, 0));

    // Zero or negative cadence does not defer when session/uploads are idle
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, 0.0f, 0));
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, -0.0f, 0));
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, -5.0f, 0));

    // Non-finite cadence values must not falsely trigger deferral
    const float nanVal = std::numeric_limits<float>::quiet_NaN();
    const float infVal = std::numeric_limits<float>::infinity();
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, nanVal, 0));
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, infVal, 0));
    EXPECT_FALSE(echenon::SessionManager::shouldDeferOta(false, -infVal, 0));
}

// =============================================================================
// 3. OTA Deferral Logic — Pending Upload Queue
// =============================================================================

TEST(OtaDeferralTest, PendingUploadsDeferOta) {
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(false, 0.0f, 1));
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(false, 0.0f, 4));
    EXPECT_TRUE(echenon::SessionManager::shouldDeferOta(true, 90.0f, 2));
}

// =============================================================================
// 4. Flash-Resident MCP Tool Schemas — Zero-Heap Registration & JSON Validity
// =============================================================================

TEST(McpSchemasTest, RegistersAllFiveFlashResidentSchemasWithoutLegacyStrings) {
    MCPToolRegistry registry;

    registry.addTool(
        "echenon_calibration",
        "Control calibration wizard",
        echenon::mcp_schemas::kCalibrationSchemaJson,
        noopMcpHandler, nullptr, true);
    registry.addTool(
        "echenon_recalibration",
        "Manage recalibration points",
        echenon::mcp_schemas::kRecalibrationSchemaJson,
        noopMcpHandler, nullptr, true);
    registry.addTool(
        "echenon_upload_power_table",
        "Upload CSV power table",
        echenon::mcp_schemas::kUploadPowerTableSchemaJson,
        noopMcpHandler, nullptr, true);
    registry.addTool(
        "echenon_set_ftms_smoothing",
        "Set FTMS smoothing window",
        echenon::mcp_schemas::kSetFtmsSmoothingSchemaJson,
        noopMcpHandler, nullptr, true);
    registry.addTool(
        "echenon_rig_command",
        "Send CalibrationRig command",
        echenon::mcp_schemas::kRigCommandSchemaJson,
        noopMcpHandler, nullptr, true);

    ASSERT_EQ(registry.size(), 5u);

    struct ExpectedTool {
        const char* name;
        const char* literal;
    };
    const ExpectedTool expected[] = {
        {"echenon_calibration",        echenon::mcp_schemas::kCalibrationSchemaJson},
        {"echenon_recalibration",      echenon::mcp_schemas::kRecalibrationSchemaJson},
        {"echenon_upload_power_table", echenon::mcp_schemas::kUploadPowerTableSchemaJson},
        {"echenon_set_ftms_smoothing", echenon::mcp_schemas::kSetFtmsSmoothingSchemaJson},
        {"echenon_rig_command",        echenon::mcp_schemas::kRigCommandSchemaJson},
    };

    for (const auto& item : expected) {
        const MCPToolEntry* entry = registry.findTool(item.name);
        ASSERT_NE(entry, nullptr) << "Missing tool: " << item.name;
        EXPECT_EQ(entry->rawSchemaJson, item.literal);
        EXPECT_TRUE(entry->legacySchemaJson.empty());
        EXPECT_EQ(entry->getSchemaJson(), item.literal);
        EXPECT_TRUE(entry->mutatesState);

        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, entry->getSchemaJson());
        ASSERT_EQ(err, DeserializationError::Ok) << item.name << ": " << err.c_str();
        EXPECT_STREQ(doc["type"] | "", "object");
        EXPECT_TRUE(doc["properties"].is<JsonObject>());
        EXPECT_TRUE(doc["required"].is<JsonArray>());
    }
}

TEST(McpSchemasTest, SchemaFieldsMatchToolContracts) {
    // 1. echenon_calibration
    {
        JsonDocument doc;
        ASSERT_EQ(deserializeJson(doc, echenon::mcp_schemas::kCalibrationSchemaJson),
                  DeserializationError::Ok);
        EXPECT_STREQ(doc["properties"]["action"]["type"] | "", "string");
        JsonArray en = doc["properties"]["action"]["enum"].as<JsonArray>();
        ASSERT_EQ(en.size(), 4u);
        EXPECT_STREQ(en[0] | "", "start");
        EXPECT_STREQ(en[1] | "", "stop");
        EXPECT_STREQ(en[2] | "", "record");
        EXPECT_STREQ(en[3] | "", "reset");
        EXPECT_STREQ(doc["properties"]["level"]["type"] | "", "integer");
        EXPECT_EQ(doc["properties"]["level"]["minimum"].as<int>(), 1);
        EXPECT_EQ(doc["properties"]["level"]["maximum"].as<int>(), 32);
        ASSERT_EQ(doc["required"].size(), 1u);
        EXPECT_STREQ(doc["required"][0] | "", "action");
    }

    // 2. echenon_recalibration
    {
        JsonDocument doc;
        ASSERT_EQ(deserializeJson(doc, echenon::mcp_schemas::kRecalibrationSchemaJson),
                  DeserializationError::Ok);
        EXPECT_STREQ(doc["properties"]["action"]["type"] | "", "string");
        JsonArray en = doc["properties"]["action"]["enum"].as<JsonArray>();
        ASSERT_EQ(en.size(), 2u);
        EXPECT_STREQ(en[0] | "", "add_point");
        EXPECT_STREQ(en[1] | "", "reset");
        EXPECT_STREQ(doc["properties"]["level"]["type"] | "", "integer");
        EXPECT_EQ(doc["properties"]["level"]["minimum"].as<int>(), 1);
        EXPECT_EQ(doc["properties"]["level"]["maximum"].as<int>(), 32);
        EXPECT_STREQ(doc["properties"]["power"]["type"] | "", "number");
        EXPECT_EQ(doc["properties"]["power"]["minimum"].as<int>(), 0);
        ASSERT_EQ(doc["required"].size(), 1u);
        EXPECT_STREQ(doc["required"][0] | "", "action");
    }

    // 3. echenon_upload_power_table
    {
        JsonDocument doc;
        ASSERT_EQ(deserializeJson(doc, echenon::mcp_schemas::kUploadPowerTableSchemaJson),
                  DeserializationError::Ok);
        EXPECT_STREQ(doc["properties"]["csv"]["type"] | "", "string");
        ASSERT_EQ(doc["required"].size(), 1u);
        EXPECT_STREQ(doc["required"][0] | "", "csv");
    }

    // 4. echenon_set_ftms_smoothing
    {
        JsonDocument doc;
        ASSERT_EQ(deserializeJson(doc, echenon::mcp_schemas::kSetFtmsSmoothingSchemaJson),
                  DeserializationError::Ok);
        EXPECT_STREQ(doc["properties"]["seconds"]["type"] | "", "number");
        EXPECT_EQ(doc["properties"]["seconds"]["minimum"].as<int>(), 0);
        EXPECT_EQ(doc["properties"]["seconds"]["maximum"].as<int>(), 10);
        ASSERT_EQ(doc["required"].size(), 1u);
        EXPECT_STREQ(doc["required"][0] | "", "seconds");
    }

    // 5. echenon_rig_command
    {
        JsonDocument doc;
        ASSERT_EQ(deserializeJson(doc, echenon::mcp_schemas::kRigCommandSchemaJson),
                  DeserializationError::Ok);
        EXPECT_STREQ(doc["properties"]["command"]["type"] | "", "string");
        ASSERT_EQ(doc["required"].size(), 1u);
        EXPECT_STREQ(doc["required"][0] | "", "command");
    }
}
