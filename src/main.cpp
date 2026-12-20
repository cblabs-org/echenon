/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/main.cpp
 * Description: Application composition root, peer module registration, and Arduino setup/loop entry points.
 *
 * Exported Functions/Classes:
 * - setup():               Arduino entry point wiring peer modules, BLE/FTMS/Session/Upload/OTA, and framework boot
 * - loop():                Arduino main loop advancing app.tick(), epoch propagation, and SignalLogger tick
 * - getValidEpoch():       Return SNTP-synced Unix epoch or 0 when unsynchronized
 * - onSessionEndPersist(): Static EventBus callback persisting finalized rides (WITH_SESSION)
 * - isRideActiveForOta():  Static OTA deferral veto callback during active rides/uploads (WITH_OTA)
 * - preRebootForOta():     Static OTA pre-reboot hook flushing ride checkpoint and serial (WITH_OTA)
 */

#include "AppFoundation.h"
#include <Arduino.h>
#include <ctime>

#include "Sensors/BikeSensorModule.hpp"
#include "Calibration/CalibrationModule.hpp"
#include "Telemetry/LiveFeed.hpp"
#include "Diagnostics/DiagnosticsModule.hpp"
#include "MCPServer.hpp"

#ifdef WITH_SIGNAL_LOGGER
#include "Diagnostics/SignalLogger.hpp"
#endif

#ifdef WITH_CALIBRATION_RIG
#include "Diagnostics/CalibrationRig.hpp"
#endif

#ifdef WITH_BLE
#include "BLEManager/BLEManager.hpp"
#include "Ble/HRMRepeater.hpp"
#include "Ble/HRMClient.hpp"
static BLEManager bleManager;
#endif

#ifdef WITH_FTMS
#include "Ble/FTMSServer.hpp"
#endif

#ifdef WITH_HR_SYNTHETIC
#include "Ble/HRSynthetic.hpp"
#endif

#if defined(WITH_ENCODER) || defined(WITH_CALIBRATION_RIG)
#if defined(BOARD_HEADER)
#include BOARD_HEADER
#else
#include "board.h"
#endif
#endif

#ifdef WITH_ENCODER
#include "EncoderModule.hpp"
static EncoderModule encoderModule;
#endif

#if defined(WITH_SESSION) || defined(WITH_OTA)
#include "Session/SessionManager.hpp"
#endif

#ifdef WITH_SESSION
#include "RideExport/RideStore.hpp"
#include "Session/SessionRoutes.hpp"
#include "Session/RidePersistence.hpp"
#include "Upload/UploadQueue.hpp"
#include "Upload/UploadRoutes.hpp"
#include "Upload/IntervalsIcuUploader.hpp"
#include "Upload/WahooUploader.hpp"
#endif

#ifdef WITH_STRAVA
#include "Upload/StravaUploader.hpp"
#endif

#ifdef WITH_TIME
#include "TimeManager/TimeManager.hpp"
#include "TimeManager/TimePreconditionContributor.hpp"
static TimeManager timeManager;
static TimePreconditionContributor timePrecondition{timeManager};
#endif

#ifdef WITH_OTA
#include "OTAUpdateManager.hpp"
#include "include/publicKey.hpp"
#include <esp_log.h>
static OTAUpdateManager otaManager;
#endif

static Application app;
static echenon::BikeSensorModule bikeSensorModule;
static echenon::CalibrationModule calibrationModule;
static echenon::LiveFeed liveFeed;
static echenon::DiagnosticsModule diagnosticsModule;
static MCPServer mcpServer;

#ifdef WITH_SIGNAL_LOGGER
static echenon::SignalLogger signalLogger;
#endif

#ifdef WITH_CALIBRATION_RIG
static echenon::CalibrationRig calibrationRig;
#endif

#ifdef WITH_BLE
static echenon::HRMRepeater hrmRepeater;
static echenon::HRMClient hrmClient;
#endif

#ifdef WITH_HR_SYNTHETIC
static echenon::HRSynthetic hrSynthetic;
#endif

#ifdef WITH_SESSION
static echenon::RideStore rideStore;
static echenon::SessionManager sessionManager(rideStore);
static echenon::UploadQueue uploadQueue(rideStore);
static echenon::SessionRoutes sessionRoutes;
static echenon::UploadRoutes uploadRoutes;
static echenon::RidePersistence ridePersistence(rideStore.fileSystem());
static echenon::IntervalsIcuUploader intervalsUploader;
static echenon::WahooUploader wahooUploader;
#endif

#ifdef WITH_STRAVA
static echenon::StravaUploader stravaUploader;
#endif

static constexpr uint32_t VALID_EPOCH_THRESHOLD = 1700000000u; // Valid SNTP epoch floor (~2023-11-15 UTC)

/// Return current wall-clock epoch if NTP-synced, else 0.
static uint32_t getValidEpoch() {
    uint32_t e = static_cast<uint32_t>(time(nullptr));
    return (e >= VALID_EPOCH_THRESHOLD) ? e : 0;
}

#ifdef WITH_SESSION
/// Static free function callback for ride persistence on session end (GRAVE-05 safe).
/// Accesses file-scope statics ridePersistence and rideStore directly.
static void onSessionEndPersist(const char*, const void* data, void*) {
    if (!data) return;
    const auto* ev = static_cast<const echenon::SessionStateChangeEvent*>(data);
    if (ev->newState != echenon::SessionState::ENDED || ev->sessionId == 0) return;
    if (!ridePersistence.isEnabled()) return;

    // Load the completed ride from rideStore's stored rides
    echenon::RideSummary summary;
    std::vector<echenon::RideRecord> records;
    if (rideStore.loadStoredRide(ev->sessionId, summary, records) && !records.empty()) {
        echenon::RideFileHeader header;
        header.magic = echenon::RIDE_FILE_MAGIC;
        header.version = echenon::RIDE_FILE_VERSION;
        header.flags = echenon::RIDE_HEADER_FLAG_FINALIZED |
                       (summary.ntp_valid ? echenon::RIDE_HEADER_FLAG_NTP_VALID : 0);
        header.session_id = summary.session_id;
        header.start_epoch_s = summary.start_epoch_s;
        ridePersistence.saveRide(ev->sessionId, header, records.data(),
                                 static_cast<uint16_t>(records.size()));
    }
}
#endif

#ifdef WITH_OTA
/// Zero-heap OTA deferral veto callback (GRAVE-05 safe).
/// Defers automatic OTA checks/installs during active/paused rides,
/// crank rotation (including the 5 s auto-start delay), or pending uploads.
static bool isRideActiveForOta(void*) {
#ifdef WITH_SESSION
    const echenon::SessionState st = sessionManager.getState();
    const bool sessionBusy = (st == echenon::SessionState::ACTIVE ||
                              st == echenon::SessionState::PAUSED);
    const size_t pendingUploads = uploadQueue.getPendingCount();
#else
    const bool sessionBusy = false;
    const size_t pendingUploads = 0;
#endif
    return echenon::SessionManager::shouldDeferOta(
        sessionBusy, bikeSensorModule.getCadenceRPM(), pendingUploads);
}

/// Zero-heap pre-reboot hook for OTA restarts (GRAVE-05 safe).
/// Flushes active ride checkpoint and serial buffer before restart.
static void preRebootForOta(void*) {
    ESP_LOGI("Echenon", "preRebootForOta: flushing active state before restart");
#ifdef WITH_SESSION
    if (rideStore.isSessionActive()) {
        rideStore.flushCheckpoint();
    }
#endif
    Serial.flush();
}
#endif

/// Arduino firmware entry point: wires modules, initializes framework, and subscribes event handlers.
void setup() {
    Serial.begin(115200);
    app.setAppName("Echenon");
    app.getWifiManager().setDefaultHostname("echenon");

    // Wire core peer dependencies
    bikeSensorModule.setCalibrationWizard(&calibrationModule.calibrationWizard());
    bikeSensorModule.setDiagnosticsModule(&diagnosticsModule);
    bikeSensorModule.setLiveFeed(&liveFeed);

    calibrationModule.setConfigManager(&app.getConfigManager());
    calibrationModule.setAuthManager(&app.getAuthManager());
    calibrationModule.setBikeSensorModule(&bikeSensorModule);
    calibrationModule.setDiagnosticsModule(&diagnosticsModule);

    liveFeed.setWebServerManager(&app.getWebServerManager());
    liveFeed.setAuthManager(&app.getAuthManager());
    liveFeed.setBikeSensorModule(&bikeSensorModule);
    liveFeed.setDiagnosticsModule(&diagnosticsModule);

#ifdef WITH_SIGNAL_LOGGER
    calibrationModule.setSignalLogger(&signalLogger);
    liveFeed.setSignalLogger(&signalLogger);
#endif

#ifdef WITH_CALIBRATION_RIG
    calibrationModule.setCalibrationRig(&calibrationRig);
    bikeSensorModule.setCalibrationRig(&calibrationRig);
#endif

    // Register peer modules — compile-time introspection detects implemented interfaces
    app.registerModule(&bikeSensorModule);
    app.registerModule(&calibrationModule);
    app.registerModule(&liveFeed);
    mcpServer.setAppName("Echenon");
    app.registerModule(&mcpServer);

#ifdef WITH_ENCODER
    for (size_t i = 0; i < BOARD_ENCODER_COUNT; i++) {
        encoderModule.addEncoder(BOARD_ENCODERS[i]);
    }
    encoderModule.begin(app);
    app.registerModule(&encoderModule);
#endif

#if defined(WITH_BLE) && defined(WITH_FTMS)
    // Construct FTMSServer with EventBus reference and inject into peer modules
    static echenon::FTMSServer ftmsServer(app.getEventBus());
    bikeSensorModule.setFTMSServer(&ftmsServer);
    calibrationModule.setFTMSServer(&ftmsServer);
#endif

#ifdef WITH_BLE
    bikeSensorModule.setHRMClient(&hrmClient);
    calibrationModule.setHRMClient(&hrmClient);
    liveFeed.setHRMClient(&hrmClient);

    bleManager.setDefaultAdvertisedName("Echenon");
    bleManager.registerServiceProvider(&hrmRepeater);
    bleManager.registerClientProvider(&hrmClient);
#ifdef WITH_FTMS
    bleManager.registerServiceProvider(&ftmsServer);
#endif
    app.registerModule(&bleManager);
    app.registerModule(&hrmClient);
#ifdef WITH_FTMS
    app.registerModule(&ftmsServer);
#endif
#endif

#ifdef WITH_HR_SYNTHETIC
    hrSynthetic.setEventBus(&app.getEventBus());
    app.registerModule(&hrSynthetic);
#endif

#ifdef WITH_SESSION
    sessionManager.setEventBus(&app.getEventBus());
    uploadQueue.setEventBus(&app.getEventBus());
    bikeSensorModule.setSessionManager(&sessionManager);
    calibrationModule.setSessionManager(&sessionManager);
    calibrationModule.setRidePersistence(&ridePersistence);
    liveFeed.setSessionManager(&sessionManager);
#ifdef WITH_BLE
    uploadQueue.setBLEManager(&bleManager);
#endif
#ifdef WITH_STRAVA
    stravaUploader.setKeyManager(&app.getKeyManager());
    stravaUploader.setMetadataSaveCallback([](uint32_t, const std::string&, void*) {
        return app.getConfigManager().saveModuleConfig(&stravaUploader);
    });
    uploadQueue.setUploader(&stravaUploader);
    uploadRoutes.setStravaUploader(&stravaUploader);
    app.registerModule(&stravaUploader);
#endif
    intervalsUploader.setKeyManager(&app.getKeyManager());
    intervalsUploader.setSecretRegistrar(echenon::IntervalsIcuUploader::defaultRegisterSecret);
    uploadQueue.registerSink(&intervalsUploader);
    uploadRoutes.setIntervalsUploader(&intervalsUploader);
    app.registerModule(&intervalsUploader);

    wahooUploader.setKeyManager(&app.getKeyManager());
    wahooUploader.setSecretRegistrar(echenon::WahooUploader::defaultRegisterSecret);
    wahooUploader.setMetadataSaveCallback([](uint32_t, const std::string&, void*) {
        return app.getConfigManager().saveModuleConfig(&wahooUploader);
    });
    uploadQueue.registerSink(&wahooUploader);
    uploadRoutes.setWahooUploader(&wahooUploader);
    app.registerModule(&wahooUploader);

    uploadRoutes.setUploadQueue(&uploadQueue);
    uploadRoutes.setAuthManager(&app.getAuthManager());
    uploadRoutes.setConfigManager(&app.getConfigManager());

    sessionRoutes.setSessionManager(&sessionManager);
    sessionRoutes.setRideStore(&rideStore);
    sessionRoutes.setUploadQueue(&uploadQueue);
    sessionRoutes.setAuthManager(&app.getAuthManager());
    sessionRoutes.setConfigManager(&app.getConfigManager());

    app.registerModule(&sessionManager);
    app.registerModule(&uploadQueue);
    app.registerModule(&sessionRoutes);
    app.registerModule(&uploadRoutes);
#endif

#ifdef WITH_TIME
    timeManager.setConfigManager(&app.getConfigManager());
    timeManager.setEventBus(&app.getEventBus());
    app.registerModule(&timeManager);
    app.registerModule(&timePrecondition);
#endif

    app.disableDefaultAppTab();
    app.setWifiPreconditionRole(PreconditionRole::Operational);

#ifdef WITH_OTA
    otaManager.setDefaultAutoCheck(true);
    otaManager.setDefaultCheckOnBoot(false);
    app.registerModule(&otaManager);
#endif

    FrameworkConfig config;
#ifdef WITH_OTA
    config.otaPublicKey       = reinterpret_cast<const char*>(public_key_pem);
    config.otaManifestUrl     = "https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json";
    config.otaReleaseNotesUrl = "https://github.com/cblabs-org/echenon/releases/tag/{version}";
    config.otaToken           = nullptr;
#endif
    app.begin(config);

#ifdef WITH_TIME
    timeManager.begin();
#endif

    mcpServer.begin(
        app.getMcpContributors(),
        &app.getConfigManager(),
#ifdef WITH_TIME
        &timeManager,
#else
        nullptr,
#endif
        &app.getWifiManager(),
        &app.getAuthManager(),
        &app.getDataManager()
    );

#ifdef WITH_BLE
    bleManager.begin(app);
#endif

    if (!app.isOtaMaintenanceBoot()) {
        // 1. Initialize diagnostics event log and record boot event
        diagnosticsModule.begin();
        diagnosticsModule.recordBoot(getValidEpoch(), millis() / 1000);

        // 2. Initialize bike sensors and default power model (former s_sensorsStarted / s_powerStarted)
        bikeSensorModule.begin();

        // 3. Wire calibration wizard/recalibration UI and sync physics params
        calibrationModule.begin();

#ifdef WITH_FTMS
        // 4. Phase-offset LiveFeed 250 ms after FTMS epoch so BLE and WS interleave (former s_ftmsPhaseSeeded)
        liveFeed.seedBroadcastTime(250);
#endif

#ifdef WITH_SIGNAL_LOGGER
        // 5. Wire EventBus and start SignalLogger DMA capture (former s_eventBusWired + _signalLogger.begin())
        signalLogger.setEventBus(&app.getEventBus());
        signalLogger.begin();
#endif

#ifdef WITH_CALIBRATION_RIG
        // 6. Initialize automated CalibrationRig GPIO pins (former s_rigStarted)
        calibrationRig.begin(PIN_RIG_ENC_A, PIN_RIG_ENC_B, PIN_RIG_CADENCE);
#endif

#ifdef WITH_BLE
        // SPEC §8.4: slowRetryMs is fixed at 15000 ms (15 s). This is not
        // user-configurable — it is applied unconditionally at every boot.
        JsonDocument bleCfg;
        bleCfg["slowRetryMs"] = 15000;
        bleManager.applyConfig(bleCfg.as<JsonObject>());
        hrmClient.setEventBus(&app.getEventBus());
        hrmRepeater.subscribe(app.getEventBus());
#endif

#if defined(WITH_BLE) && defined(WITH_FTMS)
        ftmsServer.begin();  // Subscribes to HR EventBus topic
#endif

#ifdef WITH_SESSION
        rideStore.begin();
        rideStore.recoverInterruptedSession();
        ridePersistence.begin();
        sessionManager.begin();
#ifdef WITH_STRAVA
        stravaUploader.begin();
#endif
        intervalsUploader.begin();
        wahooUploader.begin();
        uploadQueue.begin();
        app.getEventBus().subscribe(
            echenon::EVENT_SESSION_TOPIC,
            [](const char*, const void* data, void*) {
                if (data == nullptr) return;
                const auto* ev = static_cast<const echenon::SessionStateChangeEvent*>(data);
                uint32_t epoch = getValidEpoch();
                // Record session state changes in diagnostics log with real epoch
                if (ev->newState == echenon::SessionState::ACTIVE) {
                    diagnosticsModule.recordSessionStart(epoch, ev->sessionId);
                } else if (ev->newState == echenon::SessionState::ENDED) {
                    diagnosticsModule.recordSessionEnd(epoch, 0, 0);
                }
                if (ev->newState == echenon::SessionState::ENDED &&
                    ev->sessionId != 0 && uploadQueue.isAutoUploadEnabled()) {
                    uploadQueue.enqueueSession(ev->sessionId, millis());
                }
            });
        // Subscribe ride persistence trigger — static free function (GRAVE-05 safe)
        app.getEventBus().subscribe(echenon::EVENT_SESSION_TOPIC, onSessionEndPersist);
#endif
    }

#ifdef WITH_OTA
    otaManager.begin(app);
    otaManager.setDeferralCheck(isRideActiveForOta, nullptr);
    otaManager.setPreRebootHook(preRebootForOta, nullptr);
    otaManager.markAppValid();
#endif
}

/// Arduino main loop: advances framework tick and propagates wall-clock epoch.
void loop() {
    app.tick();

    // Propagate wall-clock epoch to DiagnosticsModule for diagnostic timestamps.
    // Checked every loop iteration — getValidEpoch() is cheap (single syscall).
    diagnosticsModule.updateEpoch(getValidEpoch());

#ifdef WITH_SIGNAL_LOGGER
    if (!app.isOtaMaintenanceBoot()) {
        signalLogger.tick(millis());
    }
#endif

    delay(1);  // Yield to RTOS idle task — feeds the TWDT
}
