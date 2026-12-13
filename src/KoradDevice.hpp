#pragma once
#include <thread>
#include <atomic>
#include <mutex>
#include <vector>
#include <deque>
#include <string>
#include <chrono>
#include <functional>
#include <filesystem>

#include "SerialManager.hpp"

struct TelemetryBuffers {
    std::vector<double> times;
    std::vector<double> volts;
    std::vector<double> amps;
    std::vector<double> watts;
};

struct SequenceStep {
    float voltage = 0.0f;
    float current = 0.0f;
    float duration = 0.0f;
};

class KoradDevice {
public:
    explicit KoradDevice(SerialManager& serial);
    ~KoradDevice();

    void startPolling();
    void stopPolling();

    void setVoltage(float volts);
    void setCurrent(float amps);
    void setOutput(bool enable);
    void setOVP(bool enable);
    void setOCP(bool enable);
    void shutdown();

    // M1-M5
    void recallMemory(int slot);
    void saveMemory(int slot);

    // Protections
    bool isOvpEnabled() const { return m_ovpState.load(); }
    bool isOcpEnabled() const { return m_ocpState.load(); }

    // Display values
    float getTargetVoltage() const { return m_setVoltage; }
    float getTargetCurrent() const { return m_setCurrent; }
    bool consumeSetpointsDirty() { return m_setpointsDirty.exchange(false); }

    // Limits
    float getMaxVoltage() const { return m_maxVoltage.load(); }
    float getMaxCurrent() const { return m_maxCurrent.load(); }
    float getMaxPower() const { return (m_maxPower.load()); }

    // Sequence
    void startSequence(const std::vector<SequenceStep>& steps, bool loop);
    void stopSequence();
    bool isSequenceRunning() const { return m_seqRunning; }
    int getCurrentSequenceStep() const { return m_currentStepIdx; }

    // CSV export
    bool exportToCSV(const std::filesystem::path& filepath) const;

    // Telemetry
    float getMeasuredVoltage() const { return m_vOut; }
    float getMeasuredCurrent() const { return m_iOut; }
    float getMeasuredPower() const { return m_vOut * m_iOut; }
    bool isOutputEnabled() const { return m_outputState; }
    bool isConstantCurrent() const { return m_isCC; }
    std::string getDeviceIdentity() const;

    uint64_t getHistoryVersion() const { return m_historyVersion.load(); }
    void copyHistoryTo(TelemetryBuffers& outBuffers) const;
    void clearHistory();

private:
    void pollLoop();
    void processSequence(std::chrono::steady_clock::time_point now);
    void syncSetpointsFromDevice();
    void detectLimitsFromIdn(const std::string& idn);

    void writeVoltageSync(float volts);
    void writeCurrentSync(float amps);
    void writeOutputSync(bool enable);
    void writeOvpSync(bool enable);
    void writeOcpSync(bool enable);
    void enqueueCommand(std::function<void()> cmd);

    SerialManager& m_serial;
    std::thread m_pollThread;
    std::atomic<bool> m_polling{ false };

    // Telemetry
    std::atomic<float> m_vOut{ 0.0f };
    std::atomic<float> m_iOut{ 0.0f };
    std::atomic<float> m_setVoltage{ 0.0f };
    std::atomic<float> m_setCurrent{ 0.0f };
    std::atomic<bool> m_outputState{ false };
    std::atomic<bool> m_isCC{ true };
    std::atomic<bool> m_setpointsDirty{ false };

    // Sequence
    std::atomic<bool> m_seqRunning{ false };
    std::atomic<int> m_currentStepIdx{ -1 };
    bool m_seqLoop = false;
    std::vector<SequenceStep> m_seqSteps;
    double m_activeTimeSec = 0.0;
    std::chrono::steady_clock::time_point m_lastPollTime;
    std::chrono::steady_clock::time_point m_stepStartTime;
    std::chrono::steady_clock::time_point m_startTime;
    const size_t MAX_HISTORY_POINTS = 20000;

    mutable std::mutex m_dataMutex;
    std::string m_idn = "Not connected";

    // Protections
    std::atomic<bool> m_ovpState{ false };
    std::atomic<bool> m_ocpState{ false };

    // Limits (3005P)
    std::atomic<float> m_maxVoltage{ 31.0f };
    std::atomic<float> m_maxCurrent{ 5.1f };
    std::atomic<float> m_maxPower{ 158.1f };

    // Telemetry
    TelemetryBuffers m_history;
    std::atomic<uint64_t> m_historyVersion{ 0 };

    std::mutex m_cmdMutex;
    std::deque<std::function<void()>> m_cmdQueue;
};
