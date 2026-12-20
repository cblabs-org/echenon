/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: test/test_native/test_recalibration.cpp
 * Description: Native unit tests for CalibrationWizard and RecalibrationUI point fitting and power table updates.
 */

#include <gtest/gtest.h>
#include "Calibration/CalibrationWizard.hpp"
#include "Calibration/CalibrationWizard.cpp"
#include "Calibration/RecalibrationUI.hpp"
#include "Calibration/RecalibrationUI.cpp"
#include "Sensors/ResistanceSensor.hpp"
#include "Sensors/CadenceSensor.hpp"
#include "PowerModel/LevelMapping.hpp"
#include "PowerModel/PowerTable.hpp"
#include "PowerModel/PowerEngine.hpp"
#include <cmath>

using namespace echenon;

// =============================================================================
// CalibrationWizard Tests (WO-02.3)
// =============================================================================

TEST(CalibrationWizardTest, StartStop) {
    CalibrationWizard wizard;
    EXPECT_FALSE(wizard.isActive());
    EXPECT_FALSE(wizard.isComplete());
    EXPECT_EQ(wizard.getCurrentStep(), 0);
    EXPECT_EQ(wizard.getState(), CalibrationWizard::State::IDLE);

    wizard.start();
    EXPECT_TRUE(wizard.isActive());
    EXPECT_FALSE(wizard.isComplete());
    EXPECT_EQ(wizard.getCurrentStep(), 1);
    EXPECT_EQ(wizard.getState(), CalibrationWizard::State::STARTED);

    wizard.stop();
    EXPECT_FALSE(wizard.isActive());
    EXPECT_FALSE(wizard.isComplete());
    EXPECT_EQ(wizard.getCurrentStep(), 0);
    EXPECT_EQ(wizard.getState(), CalibrationWizard::State::IDLE);
}

TEST(CalibrationWizardTest, RecordAll32Levels) {
    ResistanceSensor sensor(1);
    CalibrationWizard wizard(&sensor);

    wizard.start();

    for (uint8_t lvl = 1; lvl <= 32; ++lvl) {
        EXPECT_TRUE(wizard.isActive());
        EXPECT_EQ(wizard.getCurrentStep(), lvl);

        // Inject simulated wiper value for this level
        uint16_t simWiper = static_cast<uint16_t>(100 + lvl * 35);
        sensor.injectSample(simWiper);

        EXPECT_TRUE(wizard.recordLevel(lvl));
    }

    EXPECT_FALSE(wizard.isActive());
    EXPECT_TRUE(wizard.isComplete());
    EXPECT_TRUE(wizard.isPosDone());
    EXPECT_EQ(wizard.getState(), CalibrationWizard::State::COMPLETED);
}

TEST(CalibrationWizardTest, TableValuesMatchInjected) {
    ResistanceSensor sensor(1);
    CalibrationWizard wizard(&sensor);

    wizard.start();

    uint16_t injected[32];
    for (int i = 0; i < 32; ++i) {
        injected[i] = static_cast<uint16_t>(165 + i * 36);
        sensor.reset(static_cast<float>(injected[i]));
        EXPECT_TRUE(wizard.recordLevel(static_cast<uint8_t>(i + 1)));
    }

    const uint16_t* tbl = wizard.getTable();
    ASSERT_NE(tbl, nullptr);
    for (int i = 0; i < 32; ++i) {
        EXPECT_EQ(tbl[i], injected[i]);
        EXPECT_EQ(wizard.getTableEntry(static_cast<uint8_t>(i + 1)), injected[i]);
    }

    // Boundary checks
    EXPECT_EQ(wizard.getTableEntry(0), 0);
    EXPECT_EQ(wizard.getTableEntry(33), 0);
}

TEST(CalibrationWizardTest, OutOfOrderRejection) {
    ResistanceSensor sensor(1);
    CalibrationWizard wizard(&sensor);

    wizard.start();
    EXPECT_EQ(wizard.getCurrentStep(), 1);

    // Attempt to record level 2 when expecting level 1
    EXPECT_FALSE(wizard.recordLevel(2));
    EXPECT_EQ(wizard.getCurrentStep(), 1);

    // Record level 1 correctly
    sensor.injectSample(200);
    EXPECT_TRUE(wizard.recordLevel(1));
    EXPECT_EQ(wizard.getCurrentStep(), 2);

    // Attempt to re-record level 1
    EXPECT_FALSE(wizard.recordLevel(1));
    EXPECT_EQ(wizard.getCurrentStep(), 2);
}

TEST(CalibrationWizardTest, ResetRestoresIdle) {
    ResistanceSensor sensor(1);
    CalibrationWizard wizard(&sensor);

    wizard.start();
    sensor.injectSample(200);
    wizard.recordLevel(1);
    EXPECT_EQ(wizard.getTableEntry(1), 200);

    wizard.reset();
    EXPECT_FALSE(wizard.isActive());
    EXPECT_FALSE(wizard.isComplete());
    EXPECT_FALSE(wizard.isPosDone());
    EXPECT_EQ(wizard.getCurrentStep(), 0);
    EXPECT_EQ(wizard.getTableEntry(1), 0);
}

// =============================================================================
// RecalibrationUI Tests (WO-02.3)
// =============================================================================

TEST(RecalibrationUITest, PointStorage) {
    RecalibrationUI ui;
    EXPECT_EQ(ui.getPointCount(), 0u);
    EXPECT_TRUE(ui.getPoints().empty());

    bool ok = ui.addPoint(5, 120.0f, 33, 75.0f, 300, 1000);
    EXPECT_TRUE(ok);
    EXPECT_EQ(ui.getPointCount(), 1u);

    const auto& pts = ui.getPoints();
    ASSERT_EQ(pts.size(), 1u);
    EXPECT_EQ(pts[0].echelonLevel, 5);
    EXPECT_FLOAT_EQ(pts[0].reportedPower, 120.0f);
    EXPECT_EQ(pts[0].internalLevel, 33);
    EXPECT_FLOAT_EQ(pts[0].cadenceRPM, 75.0f);
    EXPECT_EQ(pts[0].wiperCount, 300);
    EXPECT_EQ(pts[0].timestamp, 1000u);
}

TEST(RecalibrationUITest, MaxLimitBoundedTo100) {
    RecalibrationUI ui;
    EXPECT_EQ(ui.getMaxPoints(), 100u);

    // Add 105 distinct points across levels and cadence bins
    for (int i = 0; i < 105; ++i) {
        uint8_t lvl = static_cast<uint8_t>((i % 32) + 1);
        float rpm = static_cast<float>((i / 32) * 25 + 10);
        bool added = ui.addPoint(lvl, 100.0f + i, 10, rpm, 250, 1000 + i);
        if (i < 100) {
            EXPECT_TRUE(added) << "Failed to add point " << i;
        } else {
            EXPECT_FALSE(added) << "Should have rejected point " << i << " beyond max 100";
        }
    }

    EXPECT_EQ(ui.getPointCount(), 100u);
    EXPECT_EQ(ui.getPoints().size(), 100u);
}

TEST(RecalibrationUITest, ResetClearsPoints) {
    RecalibrationUI ui;
    ui.addPoint(1, 50.0f, 0, 60.0f, 150, 500);
    ui.addPoint(2, 60.0f, 8, 60.0f, 180, 600);
    ui.addPoint(3, 70.0f, 16, 60.0f, 210, 700);
    EXPECT_EQ(ui.getPointCount(), 3u);

    ui.reset();
    EXPECT_EQ(ui.getPointCount(), 0u);
    EXPECT_TRUE(ui.getPoints().empty());
}

TEST(RecalibrationUITest, AveragingReplacementRule) {
    RecalibrationUI ui;

    // Add point 1: Level 10, 150.0 W, 80 RPM (bin 16), timestamp 1000
    EXPECT_TRUE(ui.addPoint(10, 150.0f, 74, 80.0f, 488, 1000));
    EXPECT_EQ(ui.getPointCount(), 1u);
    EXPECT_FLOAT_EQ(ui.getPoints()[0].reportedPower, 150.0f);

    // Add point 2: Same level (10) and cadence in same RPM bin (81 RPM -> bin 16)
    // Should replace point 1 with new power and timestamp
    EXPECT_TRUE(ui.addPoint(10, 175.0f, 74, 81.0f, 488, 2000));
    EXPECT_EQ(ui.getPointCount(), 1u); // count remains 1
    EXPECT_FLOAT_EQ(ui.getPoints()[0].reportedPower, 175.0f); // replaced!
    EXPECT_FLOAT_EQ(ui.getPoints()[0].cadenceRPM, 81.0f);
    EXPECT_EQ(ui.getPoints()[0].timestamp, 2000u);
}

TEST(RecalibrationUITest, DifferentRpmBinAppends) {
    RecalibrationUI ui;

    // Point at 80 RPM (bin 16)
    EXPECT_TRUE(ui.addPoint(10, 150.0f, 74, 80.0f, 488, 1000));
    // Point at 90 RPM (bin 18) - different bin, same level
    EXPECT_TRUE(ui.addPoint(10, 190.0f, 74, 90.0f, 488, 2000));

    EXPECT_EQ(ui.getPointCount(), 2u);
}

TEST(RecalibrationUITest, ApplyToPowerTable) {
    PowerTable table;
    table.clear();
    EXPECT_EQ(table.tier, PowerTableTier::DEFAULT);

    RecalibrationUI ui;
    ui.addPoint(10, 175.0f, 74, 80.0f, 488, 2000); // Level 10 (idx 9), 80 RPM (bin 16)
    ui.addPoint(20, 320.0f, 156, 100.0f, 850, 3000); // Level 20 (idx 19), 100 RPM (bin 20)

    ui.applyToPowerTable(table);

    EXPECT_EQ(table.tier, PowerTableTier::RECALIBRATED);
    EXPECT_EQ(table.watts[9][16], 175);
    EXPECT_EQ(table.watts[19][20], 320);
}

// =============================================================================
// WO-05.4 (9c & 9e): OLS Endpoint Regression & Physics Parameter Scale Fitting
// =============================================================================

TEST(CalibrationWizardTest, OlsLinearEndpointRegression) {
    CalibrationWizard wizard;
    // Before posDone, endpoints default to C07 [171, 1333]
    EXPECT_FLOAT_EQ(wizard.getPotMin(), 171.0f);
    EXPECT_FLOAT_EQ(wizard.getPotMax(), 1333.0f);
    float minOut = 0.0f, maxOut = 0.0f;
    EXPECT_FALSE(wizard.fitLinearEndpoints(minOut, maxOut));
    EXPECT_FLOAT_EQ(minOut, 171.0f);
    EXPECT_FLOAT_EQ(maxOut, 1333.0f);

    // Record 32 levels along a line: wiper(L) = 160 + 38 * L (so L1 = 198, L32 = 1376)
    // Add alternating ±2 count motor-stop jitter that cancels out in OLS
    wizard.start();
    for (uint8_t lvl = 1; lvl <= 32; ++lvl) {
        int jitter = (lvl % 2 == 0) ? 2 : -2;
        if (lvl == 1 || lvl == 32) jitter = 0;
        uint16_t w = static_cast<uint16_t>(160 + 38 * static_cast<int>(lvl) + jitter);
        EXPECT_TRUE(wizard.recordLevel(lvl, w));
    }
    EXPECT_TRUE(wizard.isPosDone());
    EXPECT_TRUE(wizard.fitLinearEndpoints(minOut, maxOut));
    EXPECT_NEAR(wizard.getPotMin(), 198.0f, 1.0f);
    EXPECT_NEAR(wizard.getPotMax(), 1376.0f, 1.0f);

    // Verify normalized and continuous level helpers use fitted endpoints
    EXPECT_NEAR(wizard.wiperToNormalized(wizard.getPotMin()), 0.0f, 1e-4f);
    EXPECT_NEAR(wizard.wiperToNormalized(wizard.getPotMax()), 1.0f, 1e-4f);
    EXPECT_NEAR(wizard.wiperToLevel(wizard.getPotMin()), 1.0f, 1e-3f);
    EXPECT_NEAR(wizard.wiperToLevel(wizard.getPotMax()), 32.0f, 1e-3f);
    EXPECT_EQ(wizard.wiperToEchelon(wizard.getPotMin()), 1u);
    EXPECT_EQ(wizard.wiperToEchelon(wizard.getPotMax()), 32u);

    // Reset restores C07 defaults
    wizard.reset();
    EXPECT_FLOAT_EQ(wizard.getPotMin(), 171.0f);
    EXPECT_FLOAT_EQ(wizard.getPotMax(), 1333.0f);
}

TEST(RecalibrationUITest, ApplyToPhysicsParamsScalesEddyCoefficient) {
    RecalibrationUI ui;
    PowerPhysicsParams params;

    // Empty points -> returns false and restores default PowerEngine::A
    params.a_scale = 0.01f;
    EXPECT_FALSE(ui.applyToPhysicsParams(params));
    EXPECT_FLOAT_EQ(params.a_scale, PowerEngine::A);

    // Simulate a bike whose eddy-current magnet strength is +15% higher than baseline A
    const float scaleFactor = 1.15f;
    PowerPhysicsParams targetParams;
    targetParams.a_scale = PowerEngine::A * scaleFactor;

    // Add 3 calibration points at L16/80rpm, L20/85rpm, L24/90rpm
    struct TestPt { uint8_t lvl; float rpm; };
    TestPt testPts[] = {{16, 80.0f}, {20, 85.0f}, {24, 90.0f}};
    uint32_t ts = 1000;
    for (const auto& tp : testPts) {
        float pTilde = static_cast<float>(tp.lvl - 1) / 31.0f;
        uint16_t wiper = static_cast<uint16_t>(std::round(171.0f + pTilde * (1333.0f - 171.0f)));
        float measuredWatts = PowerEngine::computePowerFromNormalized(pTilde, tp.rpm, targetParams);
        EXPECT_TRUE(ui.addPoint(tp.lvl, measuredWatts, 0, tp.rpm, wiper, ts));
        ts += 1000;
    }

    PowerPhysicsParams fittedParams;
    EXPECT_TRUE(ui.applyToPhysicsParams(fittedParams));
    EXPECT_NEAR(fittedParams.a_scale, PowerEngine::A * scaleFactor, 2e-5f);

    // Verify the entire continuous Physics P3r surface scales smoothly
    float pL20 = PowerEngine::computePowerPhysics(20.0f, 85.0f, fittedParams);
    float pL20Expected = PowerEngine::computePowerPhysics(20.0f, 85.0f, targetParams);
    EXPECT_NEAR(pL20, pL20Expected, 0.5f);
}

// =============================================================================
// PR-20 Audit N1: isPosDone() rejects an exactly-default table
// =============================================================================

TEST(CalibrationWizardTest, IsPosDoneFalseForDefaultTable) {
    CalibrationWizard wizard;

    // Fill all 32 entries with the exact default linear interpolation values:
    //   defaultVal(l) = WORKING_RANGE_MIN + (WORKING_RANGE_MAX - WORKING_RANGE_MIN) * (l - 1) / (TOTAL_LEVELS - 1)
    // These are the same values isPosDone() computes internally as defaults.
    for (uint8_t l = 1; l <= CalibrationWizard::TOTAL_LEVELS; ++l) {
        uint16_t defaultVal = static_cast<uint16_t>(
            LevelMapping::WORKING_RANGE_MIN +
            (LevelMapping::WORKING_RANGE_MAX - LevelMapping::WORKING_RANGE_MIN) *
            (l - 1) / (CalibrationWizard::TOTAL_LEVELS - 1));
        wizard.setTableEntry(l, defaultVal);
    }

    // A table that exactly matches the default interpolation should NOT be
    // considered "done" — it means no real calibration has occurred.
    EXPECT_FALSE(wizard.isPosDone());
}
