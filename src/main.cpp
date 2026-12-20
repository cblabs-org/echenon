/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/main.cpp
 * Description: Application composition root, module registration, and Arduino setup/loop entry points.
 */

#include "AppFoundation.h"
#include <Arduino.h>
#include <ctime>
#include "echenon/EchenonModule.h"
#include "MCPServer.hpp"

#ifdef WITH_BLE
#include "BLEManager/BLEManager.hpp"
static BLEManager bleManager;
#endif

#ifdef WITH_ENCODER
#include "EncoderModule.hpp"
#include "board.h"
static EncoderModule encoderModule;
#endif

#ifdef WITH_SESSION
#include "RideExport/RideStore.hpp"
#include "Session/SessionManager.hpp"
#include "Session/SessionRoutes.hpp"
#include "Session/RidePersistence.hpp"
#include "Upload/UploadQueue.hpp"
#include "Upload/UploadRoutes.hpp"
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
static EchenonModule echenonModule;
static MCPServer mcpServer;

#ifdef WITH_SESSION
static echenon::RideStore rideStore;
static echenon::SessionManager sessionManager(rideStore);
static echenon::UploadQueue uploadQueue(rideStore);
static echenon::SessionRoutes sessionRoutes;
static echenon::UploadRoutes uploadRoutes;
static echenon::RidePersistence ridePersistence(rideStore.fileSystem());
#endif

#ifdef WITH_STRAVA
static echenon::StravaUploader stravaUploader;
#endif

/// Valid SNTP epoch threshold (2023-11-15 approx.)
static constexpr uint32_t VALID_EPOCH_THRESHOLD = 1700000000u;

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
    return EchenonModule::shouldDeferOta(
        sessionBusy, echenonModule.getCadenceRPM(), pendingUploads);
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

    // Wire dependencies
    echenonModule.setConfigManager(&app.getConfigManager());
    echenonModule.setAuthManager(&app.getAuthManager());
    echenonModule.setEventBus(&app.getEventBus());
    echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager());

    // Register — compile-time introspection detects implemented interfaces
    app.registerModule(&echenonModule);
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
    // Construct FTMSServer with EventBus reference and inject into EchenonModule
    static echenon::FTMSServer ftmsServer(app.getEventBus());
    echenonModule.setFTMSServer(&ftmsServer);
#endif

#ifdef WITH_BLE
    bleManager.setDefaultAdvertisedName("Echenon");
    bleManager.registerServiceProvider(&echenonModule.hrmRepeater());
    bleManager.registerClientProvider(&echenonModule.hrmClient());
#ifdef WITH_FTMS
    bleManager.registerServiceProvider(&echenonModule.getFTMSServer());
#endif
    app.registerModule(&bleManager);
    app.registerModule(&echenonModule.hrmClient());
#ifdef WITH_FTMS
    app.registerModule(&echenonModule.getFTMSServer());
#endif
#endif

#ifdef WITH_HR_SYNTHETIC
    echenonModule.hrSynthetic().setEventBus(&app.getEventBus());
    app.registerModule(&echenonModule.hrSynthetic());
#endif

#ifdef WITH_SESSION
    sessionManager.setEventBus(&app.getEventBus());
    uploadQueue.setEventBus(&app.getEventBus());
    echenonModule.setSessionManager(&sessionManager);
    echenonModule.setRidePersistence(&ridePersistence);
#ifdef WITH_BLE
    uploadQueue.setBLEManager(&bleManager);
#endif
#ifdef WITH_STRAVA
    stravaUploader.setKeyManager(&app.getKeyManager());
    stravaUploader.setMetadataSaveCallback([](uint32_t, const std::string&) {
        return app.getConfigManager().saveModuleConfig(&stravaUploader);
    });
    uploadQueue.setUploader(&stravaUploader);
    uploadRoutes.setStravaUploader(&stravaUploader);
    app.registerModule(&stravaUploader);
#endif
    echenonModule.intervalsUploader().setKeyManager(&app.getKeyManager());
    echenonModule.intervalsUploader().setSecretRegistrar(echenon::IntervalsIcuUploader::defaultRegisterSecret);
    uploadQueue.registerSink(&echenonModule.intervalsUploader());
    app.registerModule(&echenonModule.intervalsUploader());
    uploadRoutes.setIntervalsUploader(&echenonModule.intervalsUploader());
    echenonModule.wahooUploader().setKeyManager(&app.getKeyManager());
    echenonModule.wahooUploader().setSecretRegistrar(echenon::WahooUploader::defaultRegisterSecret);
    echenonModule.wahooUploader().setMetadataSaveCallback([](uint32_t, const std::string&) {
        return app.getConfigManager().saveModuleConfig(&echenonModule.wahooUploader());
    });
    uploadQueue.registerSink(&echenonModule.wahooUploader());
    app.registerModule(&echenonModule.wahooUploader());
    uploadRoutes.setWahooUploader(&echenonModule.wahooUploader());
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
        // Initialize diagnostics event log and record boot event
        echenonModule.diagnostics().begin();
        echenonModule.diagnostics().recordBoot(getValidEpoch(), millis() / 1000);

#ifdef WITH_BLE
        // SPEC §8.4: slowRetryMs is fixed at 15000 ms (15 s). This is not
        // user-configurable — it is applied unconditionally at every boot.
        JsonDocument bleCfg;
        bleCfg["slowRetryMs"] = 15000;
        bleManager.applyConfig(bleCfg.as<JsonObject>());
        echenonModule.hrmClient().setEventBus(&app.getEventBus());
        echenonModule.hrmRepeater().subscribe(app.getEventBus());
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
        echenonModule.intervalsUploader().begin();
        echenonModule.wahooUploader().begin();
        uploadQueue.begin();
        app.getEventBus().subscribe(
            echenon::EVENT_SESSION_TOPIC,
            [](const char*, const void* data, void*) {
                if (data == nullptr) return;
                const auto* ev = static_cast<const echenon::SessionStateChangeEvent*>(data);
                uint32_t epoch = getValidEpoch();
                // Record session state changes in diagnostics log with real epoch
                if (ev->newState == echenon::SessionState::ACTIVE) {
                    echenonModule.diagnostics().recordSessionStart(epoch, ev->sessionId);
                } else if (ev->newState == echenon::SessionState::ENDED) {
                    echenonModule.diagnostics().recordSessionEnd(epoch, 0, 0);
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

    // Propagate wall-clock epoch to EchenonModule for diagnostic timestamps.
    // Checked every loop iteration — getValidEpoch() is cheap (single syscall).
    echenonModule.updateEpoch(getValidEpoch());

    delay(1);  // Yield to RTOS idle task — feeds the TWDT
}
