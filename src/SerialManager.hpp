#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <serial/serial.h>

class SerialManager {
public:
    SerialManager() = default;
    ~SerialManager();

    std::vector<std::string> getAvailablePorts();
    bool connect(const std::string& portName, uint32_t baudRate);
    bool connect(const std::string& portName); // BaudRate 9600
    void disconnect();
    bool isConnected() const;
    bool writeCommand(const std::string& cmd); // Only write
    std::string query(const std::string& cmd, size_t expectedBytes = 5); // Write and response

private:
    serial::Serial m_serial;
    mutable std::mutex m_mutex;
};
