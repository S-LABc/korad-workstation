#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <regex>

#include "KoradDevice.hpp"

KoradDevice::KoradDevice(SerialManager& serial) : m_serial(serial) {
    m_startTime = std::chrono::steady_clock::now();

    m_history.times.reserve(MAX_HISTORY_POINTS);
    m_history.volts.reserve(MAX_HISTORY_POINTS);
    m_history.amps.reserve(MAX_HISTORY_POINTS);
    m_history.watts.reserve(MAX_HISTORY_POINTS);
}

KoradDevice::~KoradDevice() {
    shutdown();
}

void KoradDevice::startPolling() {
    stopPolling();

    if (!m_serial.isConnected()) return;

    {
        std::lock_guard<std::mutex> lock(m_cmdMutex);
        m_cmdQueue.clear();
    }

    m_lastPollTime = std::chrono::steady_clock::now();
    m_polling = true;
    m_pollThread = std::thread(&KoradDevice::pollLoop, this);
}

void KoradDevice::stopPolling() {
    stopSequence();
    m_polling = false;

    if (m_pollThread.joinable()) m_pollThread.join();
}

void KoradDevice::enqueueCommand(std::function<void()> cmd) {
    if (!m_serial.isConnected()) return;

    std::lock_guard<std::mutex> lock(m_cmdMutex);
    m_cmdQueue.push_back(std::move(cmd));
}

void KoradDevice::syncSetpointsFromDevice() {
    std::string vSet = m_serial.query("VSET1?", 5);
    std::string iSet = m_serial.query("ISET1?", 5);

    if (!vSet.empty()) {
        float v = std::strtof(vSet.c_str(), nullptr);
        if (v >= 0.0f && v <= m_maxVoltage.load()) {
            m_setVoltage = v;
        }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(40));

    if (!iSet.empty()) {
        float i = std::strtof(iSet.c_str(), nullptr);
        if (i >= 0.0f && i <= m_maxCurrent.load()) {
            m_setCurrent = i;
        }
    }

    m_setpointsDirty = true;
}

void KoradDevice::detectLimitsFromIdn(const std::string& idn) {
    float maxV = 30.0f;
    float maxI = 5.0f;

    // Tenma 72-xxxx
    if (idn.find("72-2535") != std::string::npos) { maxV = 30.0f; maxI = 3.0f; }
    else if (idn.find("72-2540") != std::string::npos || idn.find("72-2685") != std::string::npos) { maxV = 30.0f; maxI = 5.0f; }
    else if (idn.find("72-2545") != std::string::npos) { maxV = 60.0f; maxI = 3.0f; }
    else if (idn.find("72-2550") != std::string::npos || idn.find("72-2690") != std::string::npos) { maxV = 60.0f; maxI = 5.0f; }
    else if (idn.find("72-2930") != std::string::npos || idn.find("72-2940") != std::string::npos) { maxV = 30.0f; maxI = 10.0f; }
    else {
        // Search for the 4-digit model code: (30|60)(02|03|05|10)
        // KORAD KA3005P, KD6005P, VELLEMANPS3005D, RND 320-KA3010P...
        std::smatch match;
        std::regex modelRegex("(30|60)(02|03|05|10)");
        if (std::regex_search(idn, match, modelRegex)) {
            maxV = std::stof(match[1].str());
            maxI = std::stof(match[2].str());
        }
    }

    // Tolerance Korad (+1.0V и +0.1A) KA3005P
    m_maxVoltage = maxV + 1.0f;
    m_maxCurrent = maxI + 0.1f;
    m_maxPower = m_maxVoltage * m_maxCurrent;
}

void KoradDevice::writeVoltageSync(float volts) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "VSET1:%05.2f", volts);

    if (m_serial.writeCommand(buf)) {
        m_setVoltage = volts;
    }
}

void KoradDevice::writeCurrentSync(float amps) {
    char buf[32];
    if (m_maxCurrent < 10.0) {
        std::snprintf(buf, sizeof(buf), "VSET1:%05.3f", amps);
    }
    else {
        std::snprintf(buf, sizeof(buf), "VSET1:%05.2f", amps);
    }

    if (m_serial.writeCommand(buf)) {
        m_setCurrent = amps;
    }
}

void KoradDevice::writeOutputSync(bool enable) {
    m_serial.writeCommand(enable ? "OUT1" : "OUT0");
}

void KoradDevice::setVoltage(float volts) {
    m_setVoltage = volts;
    enqueueCommand([this, volts]() {
        writeVoltageSync(volts);
        });
}

void KoradDevice::setCurrent(float amps) {
    m_setCurrent = amps;
    enqueueCommand([this, amps]() {
        writeCurrentSync(amps);
        });
}

void KoradDevice::setOutput(bool enable) {
    enqueueCommand([this, enable]() {
        writeOutputSync(enable);
        });
}

void KoradDevice::setOVP(bool enable) {
    m_ovpState = enable;
    enqueueCommand([this, enable]() {
        writeOvpSync(enable);
        });
}

void KoradDevice::setOCP(bool enable) {
    m_ocpState = enable;
    enqueueCommand([this, enable]() {
        writeOcpSync(enable);
        });
}

void KoradDevice::writeOvpSync(bool enable) {
    if (m_serial.writeCommand(enable ? "OVP1" : "OVP0")) {
        m_ovpState = enable;
    }
}

void KoradDevice::writeOcpSync(bool enable) {
    if (m_serial.writeCommand(enable ? "OCP1" : "OCP0")) {
        m_ocpState = enable;
    }
}

void KoradDevice::shutdown() {
    stopPolling();

    if (m_serial.isConnected() && m_outputState) {
        writeOutputSync(false);
        m_outputState = false;
    }

    std::lock_guard<std::mutex> lock(m_dataMutex);
    m_idn = "Not connected";
}

void KoradDevice::recallMemory(int slot) {
    if (slot < 1 || slot > 5) return;

    enqueueCommand([this, slot]() {
        m_serial.writeCommand("RCL" + std::to_string(slot));
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        syncSetpointsFromDevice();

        // Synchronization
        writeOvpSync(m_ovpState.load());
        writeOcpSync(m_ocpState.load());
        });
}

void KoradDevice::saveMemory(int slot) {
    if (slot < 1 || slot > 5) return;

    enqueueCommand([this, slot]() {
        m_serial.writeCommand("SAV" + std::to_string(slot));
        });
}

void KoradDevice::startSequence(const std::vector<SequenceStep>& steps, bool loop) {
    if (steps.empty() || !m_serial.isConnected()) return;

    {
        std::lock_guard<std::mutex> lock(m_dataMutex);
        m_seqSteps = steps;
        m_seqLoop = loop;
        m_currentStepIdx = 0;
        m_stepStartTime = std::chrono::steady_clock::now();
    }

    float firstV = steps[0].voltage;
    float firstI = steps[0].current;
    enqueueCommand([this, firstV, firstI]() {
        writeVoltageSync(firstV);
        writeCurrentSync(firstI);
        writeOutputSync(true);
        });

    m_seqRunning = true;
}

void KoradDevice::stopSequence() {
    if (m_seqRunning.exchange(false)) {
        setOutput(false);
    }
    m_currentStepIdx = -1;
}

bool KoradDevice::exportToCSV(const std::filesystem::path& filepath) const {
    TelemetryBuffers copy;
    copyHistoryTo(copy);
    if (copy.times.empty()) return false;

    std::ofstream file(filepath);
    if (!file.is_open()) return false;

    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTm{};
#ifdef _WIN32
    localtime_s(&localTm, &nowTime);
#else
    localtime_r(&nowTime, &localTm);
#endif

    char timeBuf[32];
    std::strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", &localTm);

    std::string idn = getDeviceIdentity();
    idn.erase(std::remove(idn.begin(), idn.end(), '\r'), idn.end());
    idn.erase(std::remove(idn.begin(), idn.end(), '\n'), idn.end());
    std::replace(idn.begin(), idn.end(), '"', '\'');

    file << "Power Supply,\"" << idn << "\"\n";
    file << "Export Date," << timeBuf << "\n";
    file << "Time_s,Voltage_V,Current_A,Power_W\n";

    char lineBuf[128];
    for (size_t i = 0; i < copy.times.size(); ++i) {
        int len = std::snprintf(lineBuf, sizeof(lineBuf), "%.4f,%.3f,%.4f,%.4f\n",
            copy.times[i], copy.volts[i], copy.amps[i], copy.watts[i]);
        if (len > 0) {
            file.write(lineBuf, len);
        }
    }

    return true;
}

std::string KoradDevice::getDeviceIdentity() const {
    std::lock_guard<std::mutex> lock(m_dataMutex);
    return m_idn;
}

void KoradDevice::copyHistoryTo(TelemetryBuffers& outBuffers) const {
    std::lock_guard<std::mutex> lock(m_dataMutex);
    outBuffers = m_history;
}

void KoradDevice::clearHistory() {
    std::lock_guard<std::mutex> lock(m_dataMutex);
    m_history.times.clear();
    m_history.volts.clear();
    m_history.amps.clear();
    m_history.watts.clear();
    m_activeTimeSec = 0.0;
    m_lastPollTime = std::chrono::steady_clock::now();
    m_historyVersion++; // For UI
}

void KoradDevice::processSequence(std::chrono::steady_clock::time_point now) {
    if (!m_seqRunning) return;

    std::lock_guard<std::mutex> lock(m_dataMutex);
    int idx = m_currentStepIdx.load();
    if (idx < 0 || idx >= static_cast<int>(m_seqSteps.size())) {
        m_seqRunning = false;
        return;
    }

    double stepElapsed = std::chrono::duration<double>(now - m_stepStartTime).count();
    if (stepElapsed >= m_seqSteps[idx].duration) {
        int nextIdx = idx + 1;
        if (nextIdx >= static_cast<int>(m_seqSteps.size())) {
            if (m_seqLoop) {
                nextIdx = 0;
            }
            else {
                writeOutputSync(false);
                m_seqRunning = false;
                m_currentStepIdx = -1;
                return;
            }
        }
        m_currentStepIdx = nextIdx;
        m_stepStartTime = now;
        writeVoltageSync(m_seqSteps[nextIdx].voltage);
        writeCurrentSync(m_seqSteps[nextIdx].current);
    }
}

void KoradDevice::pollLoop() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::string id = m_serial.query("*IDN?", 64);
    {
        std::lock_guard<std::mutex> lock(m_dataMutex);
        m_idn = id.empty() ? "Unknown device" : id;
    }
    detectLimitsFromIdn(id);

    std::this_thread::sleep_for(std::chrono::milliseconds(40));
    std::string stInit = m_serial.query("STATUS?", 1);
    if (!stInit.empty()) {
        uint8_t status = static_cast<uint8_t>(stInit[0]);
        m_isCC = (status & 0x01) == 0;
        m_outputState = (status & 0x40) != 0;
    }

    // Resetting protections
    std::this_thread::sleep_for(std::chrono::milliseconds(40));
    writeOvpSync(m_ovpState.load());
    writeOcpSync(m_ocpState.load());

    syncSetpointsFromDevice();

    int statusCounter = 0;
    m_lastPollTime = std::chrono::steady_clock::now();

    while (m_polling && m_serial.isConnected()) {
        while (true) {
            std::function<void()> cmd;
            {
                std::lock_guard<std::mutex> lock(m_cmdMutex);
                if (m_cmdQueue.empty()) break;
                cmd = std::move(m_cmdQueue.front());
                m_cmdQueue.pop_front();
            }
            if (cmd) cmd();
        }

        auto now = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(now - m_lastPollTime).count();
        m_lastPollTime = now;

        processSequence(now);

        if (++statusCounter >= 2) {
            statusCounter = 0;
            std::string stStr = m_serial.query("STATUS?", 1);
            if (!stStr.empty()) {
                uint8_t status = static_cast<uint8_t>(stStr[0]);
                m_isCC = (status & 0x01) == 0;
                m_outputState = (status & 0x40) != 0;
            }
        }

        std::string vStr = m_serial.query("VOUT1?", 5);
        std::string iStr = m_serial.query("IOUT1?", 5);

        if (!vStr.empty() && !iStr.empty()) {
            float v = std::strtof(vStr.c_str(), nullptr);
            float i = std::strtof(iStr.c_str(), nullptr);
            m_vOut = v;
            m_iOut = i;

            if (m_outputState) {
                std::lock_guard<std::mutex> lock(m_dataMutex);
                m_activeTimeSec += dt;

                if (m_history.times.size() >= MAX_HISTORY_POINTS) {
                    m_history.times.erase(m_history.times.begin());
                    m_history.volts.erase(m_history.volts.begin());
                    m_history.amps.erase(m_history.amps.begin());
                    m_history.watts.erase(m_history.watts.begin());
                }

                m_history.times.push_back(m_activeTimeSec);
                m_history.volts.push_back(v);
                m_history.amps.push_back(i);
                m_history.watts.push_back(v * i);
                m_historyVersion++; // For UI
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
