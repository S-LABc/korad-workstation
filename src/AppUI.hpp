#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include <filesystem>

#include "imgui.h"
#include "ImGuiFileDialog.h"

#include "SerialManager.hpp"
#include "KoradDevice.hpp"

// UI settings
struct AppSettings {
    std::string lastPort;
    bool seqCollapsed = false;
    bool plotCollapsed = false;
    int windowW = 1080;
    int windowH = 680;
    int expandedSeqDeltaW = 342;
    int expandedPlotDeltaH = 380;
};

class AppUI {
public:
    AppUI(SerialManager& serial, KoradDevice& device, ImFont* bigFont = nullptr);
    void render();
    void setBigFont(ImFont* font) { m_bigFont = font; }

    void loadSettings(float dpiScale, const std::string& filename = "korad_settings.ini");
    void saveSettings(SDL_Window* window, const std::string& filename = "korad_settings.ini") const;

    int getSavedWindowW() const { return m_savedWindowW; }
    int getSavedWindowH() const { return m_savedWindowH; }

    int consumePendingWindowWidth();
    int consumePendingWindowHeight();

    int getMinWindowW(float dpiScale) const;
    int getMinWindowH(float dpiScale) const;

    void onScaleChanged(float scaleRatio);

    void applyPendingPanelStates();

private:
    void refreshPorts();
    void renderConnectionBar();
    void renderControlPanel();
    void renderMemoryPanel();
    void renderSequencePanel();
    void renderPlots();
    void renderFileDialogs();

    float getUIScale() const { return ImGui::GetIO().Fonts->Fonts[0]->FontSize * ImGui::GetIO().FontGlobalScale / 17.0f; }

    // Sequencer CSV save and load
    bool saveSequenceToCSV(const std::filesystem::path& filepath) const;
    bool loadSequenceFromCSV(const std::filesystem::path& filepath);

    SerialManager& m_serial;
    KoradDevice& m_device;

    ImFont* m_bigFont = nullptr;

    std::vector<std::string> m_ports;
    int m_selectedPortIdx = 0;
    std::string m_lastPortName;

    float m_targetVoltage = 0.00f;
    float m_targetCurrent = 0.000f;
    bool m_ovpEnabled = false;
    bool m_ocpEnabled = false;

    bool m_autoScroll = true;
    const ImVec4 colVoltage = ImVec4(0.20f, 0.90f, 0.30f, 1.0f); // Green (V)
    const ImVec4 colCurrent = ImVec4(0.90f, 0.70f, 0.20f, 1.0f); // Gold Yellow (A)
    const ImVec4 colPower = ImVec4(0.90f, 0.40f, 0.80f, 1.0f); // Purple (W)

    // Sequence
    std::vector<SequenceStep> m_seqSteps;
    bool m_seqLoop = false;
    std::string m_seqStatus;

    // CSV plot export
    std::string m_exportStatus;

    // Cache plot UI
    TelemetryBuffers m_plotCache;
    uint64_t m_lastPlotVersion = 0;

    // Expand and Collapse
    bool m_seqCollapsed = false;
    int m_expandedWindowW = 1080;
    int m_pendingWindowW = 0;
    bool m_plotCollapsed = false;
    int m_expandedWindowH = 680;
    int m_pendingWindowH = 0;

    int m_savedWindowW = 1080;
    int m_savedWindowH = 680;

    bool m_hasPendingSeqState = false;
    bool m_pendingSeqState = false;
    bool m_hasPendingPlotState = false;
    bool m_pendingPlotState = false;
};
