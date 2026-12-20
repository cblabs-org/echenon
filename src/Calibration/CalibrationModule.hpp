#pragma once

/*
 * Echenon (c) 2026 CB Labs
 * SPDX-License-Identifier: Apache-2.0
 * Module: src/Calibration/CalibrationModule.hpp
 * Description: Calibration, NVS "echenon" config, portal routes, tabs, and MCP tool contributor module.
 */

#include <cstddef>
#include <cstdint>

#include "interfaces/IConfigurable.hpp"
#include "interfaces/IWebContributor.hpp"
#include "interfaces/IMCPContributor.hpp"
#include "Calibration/CalibrationWizard.hpp"
#include "Calibration/RecalibrationUI.hpp"
#include "Session/RidePersistence.hpp"

class PsychicHttpServer;
class ConfigManager;
class AuthManager;
class MCPToolRegistry;
class ITabRegistry;

namespace echenon {

class BikeSensorModule;
class DiagnosticsModule;

#ifndef UNIT_TEST
class DiagnosticsRoutes;
#endif

#ifdef WITH_FTMS
class FTMSServer;
#endif

#ifdef WITH_SIGNAL_LOGGER
class SignalLogger;
#endif

#ifdef WITH_CALIBRATION_RIG
class CalibrationRig;
#endif

#ifdef WITH_SESSION
class SessionManager;
#endif

#ifdef WITH_BLE
class HRMClient;
#endif

/**
 * @brief Owns calibration state, NVS "echenon" configuration, REST/asset routes,
 *        portal navigation tabs, and MCP tools.
 *
 * Implements IConfigurable, IWebContributor, and IMCPContributor.
 */
class CalibrationModule : public IConfigurable,
                          public IWebContributor,
                          public IMCPContributor {
public:
    CalibrationModule() = default;
    ~CalibrationModule() override = default;

    // --- Lifecycle ---
    /// Wire calibration wizard/recalibration UI to BikeSensorModule sensors and sync physics params.
    void begin();

    // --- IConfigurable ---
    /// Return the NVS configuration namespace ("echenon").
    const char* getConfigNamespace() const override;
    /// Return the current configuration schema version (1).
    int getSchemaVersion() const override;
    /// Apply persisted NVS configuration (calibration, power table, diagnostics, signal logger).
    void applyConfig(const JsonObject& config) override;
    /// Serialize active module configuration into JSON for NVS persistence.
    void serializeConfig(JsonObject& config) const override;
    /// Reset module configuration and calibration state to compiled-in defaults.
    void resetConfig() override;

    // --- IWebContributor ---
    /// Register calibration, recalibration, power-table, diagnostics, and portal asset routes.
    void registerRoutes(PsychicHttpServer& server) override;
    /// Register Echenon navigation tabs in the web portal shell.
    void registerTabs(ITabRegistry& registry) override;
    /// Return the base API path prefix ("/api/echenon").
    const char* getApiPrefix() const override { return "/api/echenon"; }
    /// Return maximum permitted HTTP POST body size in bytes.
    size_t getMaxPostBody() const override { return 8192; }

    // --- IMCPContributor ---
    /// Register Echenon telemetry, calibration, power-table, FTMS smoothing, and rig MCP tools.
    void registerMCPTools(MCPToolRegistry& registry) override;

    // --- Dependency Injection (non-owning) ---
    /// Inject the framework ConfigManager pointer.
    void setConfigManager(ConfigManager* cm) { _configManager = cm; }
    /// Inject the framework AuthManager pointer for portal auth guards.
    void setAuthManager(AuthManager* am) { _authManager = am; }
    /// Inject the BikeSensorModule providing sensors, PowerEngine, and RunawayDetector.
    void setBikeSensorModule(BikeSensorModule* sensors) { _bikeSensors = sensors; }
    /// Inject the optional RidePersistence service pointer.
    void setRidePersistence(RidePersistence* rp) { _ridePersistence = rp; }
    /// Inject the DiagnosticsModule used by DiagnosticsRoutes.
    void setDiagnosticsModule(DiagnosticsModule* diag) { _diagnostics = diag; }

#ifdef WITH_FTMS
    /// Inject the FTMSServer instance for power smoothing window control.
    void setFTMSServer(FTMSServer* server) { _ftmsServer = server; }
#endif

#ifdef WITH_SIGNAL_LOGGER
    /// Inject the optional SignalLogger for config persistence and HTTP route registration.
    void setSignalLogger(SignalLogger* sl) { _signalLogger = sl; }
#endif

#ifdef WITH_CALIBRATION_RIG
    /// Inject the optional CalibrationRig for MCP rig status/command tools.
    void setCalibrationRig(CalibrationRig* rig) { _calibrationRig = rig; }
#endif

#ifdef WITH_SESSION
    /// Inject the optional SessionManager for MCP telemetry reporting.
    void setSessionManager(SessionManager* sm) { _sessionManager = sm; }
#endif

#ifdef WITH_BLE
    /// Inject the optional HRMClient for MCP telemetry reporting.
    void setHRMClient(HRMClient* hrmClient) { _hrmClient = hrmClient; }
#endif

    // --- Owned Sub-Components ---
    /// Return mutable reference to the passive position CalibrationWizard.
    CalibrationWizard& calibrationWizard() { return _calibrationWizard; }
    /// Return const reference to the passive position CalibrationWizard.
    const CalibrationWizard& calibrationWizard() const { return _calibrationWizard; }

    /// Return mutable reference to the RecalibrationUI point store.
    RecalibrationUI& recalibrationUI() { return _recalibrationUI; }
    /// Return const reference to the RecalibrationUI point store.
    const RecalibrationUI& recalibrationUI() const { return _recalibrationUI; }

private:
    void syncPhysicsCalibration();

    ConfigManager*     _configManager   = nullptr;
    AuthManager*       _authManager     = nullptr;
    BikeSensorModule*  _bikeSensors     = nullptr;
    RidePersistence*   _ridePersistence = nullptr;
    DiagnosticsModule* _diagnostics     = nullptr;

    CalibrationWizard _calibrationWizard;
    RecalibrationUI   _recalibrationUI;

    bool     _saveRidesToFlash = false;
    uint32_t _diagRideCapKb    = RidePersistence::DEFAULT_CAP_KB;

#ifndef UNIT_TEST
    DiagnosticsRoutes* _diagRoutes = nullptr;
#endif

#ifdef WITH_FTMS
    FTMSServer* _ftmsServer      = nullptr;
    float       _ftmsPowerSmoothS = 0.0f;   // FTMS power EMA window (seconds)
#endif

#ifdef WITH_SIGNAL_LOGGER
    SignalLogger* _signalLogger = nullptr;
#endif

#ifdef WITH_CALIBRATION_RIG
    CalibrationRig* _calibrationRig = nullptr;
#endif

#ifdef WITH_SESSION
    SessionManager* _sessionManager = nullptr;
#endif

#ifdef WITH_BLE
    HRMClient* _hrmClient = nullptr;
#endif
};

namespace mcp_schemas {

inline constexpr char kCalibrationSchemaJson[] =
    R"({"type":"object","properties":{"action":{"type":"string","enum":["start","stop","record","reset"]},"level":{"type":"integer","minimum":1,"maximum":32}},"required":["action"]})";

inline constexpr char kRecalibrationSchemaJson[] =
    R"({"type":"object","properties":{"action":{"type":"string","enum":["add_point","reset"]},"level":{"type":"integer","minimum":1,"maximum":32},"power":{"type":"number","minimum":0}},"required":["action"]})";

inline constexpr char kUploadPowerTableSchemaJson[] =
    R"({"type":"object","properties":{"csv":{"type":"string"}},"required":["csv"]})";

inline constexpr char kSetFtmsSmoothingSchemaJson[] =
    R"({"type":"object","properties":{"seconds":{"type":"number","minimum":0,"maximum":10}},"required":["seconds"]})";

inline constexpr char kRigCommandSchemaJson[] =
    R"({"type":"object","properties":{"command":{"type":"string"}},"required":["command"]})";

} // namespace mcp_schemas

} // namespace echenon
