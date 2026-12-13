#include <thread>
#include <chrono>

#include "SerialManager.hpp"

SerialManager::~SerialManager() {
    disconnect();
}

std::vector<std::string> SerialManager::getAvailablePorts() {
    std::vector<std::string> ports;

    for (const auto& info : serial::list_ports()) {
        ports.push_back(info.port);
    }

    return ports;
}

bool SerialManager::connect(const std::string& portName, uint32_t baudRate) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_serial.isOpen()) m_serial.close();

    try {
        m_serial.setPort(portName);
        m_serial.setBaudrate(baudRate);
        serial::Timeout timeout = serial::Timeout::simpleTimeout(50);
        m_serial.setTimeout(timeout);
        m_serial.open();

        return m_serial.isOpen();
    }
    catch (...) {
        return false;
    }
}

bool SerialManager::connect(const std::string& portName) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_serial.isOpen()) m_serial.close();

    try {
        m_serial.setPort(portName);
        m_serial.setBaudrate(9600);
        serial::Timeout timeout = serial::Timeout::simpleTimeout(50);
        m_serial.setTimeout(timeout);
        m_serial.open();

        return m_serial.isOpen();
    }
    catch (...) {
        return false;
    }
}

void SerialManager::disconnect() {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_serial.isOpen()) m_serial.close();
}

bool SerialManager::isConnected() const {
    std::lock_guard<std::mutex> lock(m_mutex);

    return m_serial.isOpen();
}

bool SerialManager::writeCommand(const std::string& cmd) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (!m_serial.isOpen()) return false;

    try {
        m_serial.write(cmd);
        std::this_thread::sleep_for(std::chrono::milliseconds(40)); // Korad needs a little delay (30 - 50 ms)

        return true;
    }
    catch (...) {
        return false;
    }
}

std::string SerialManager::query(const std::string& cmd, size_t expectedBytes) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (!m_serial.isOpen()) return "";

    try {
        m_serial.flushInput();
        m_serial.write(cmd);

        return m_serial.read(expectedBytes);
    }
    catch (...) {
        return "";
    }
}
