#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>

#include "AppUI.hpp"
#include "imgui.h"
#include "implot.h"
#include "FileDialog.hpp"

AppUI::AppUI(SerialManager& serial, KoradDevice& device, ImFont* bigFont)
    : m_serial(serial), m_device(device), m_bigFont(bigFont) {

    refreshPorts();

    // Sequence profile example
    if (m_device.getMaxCurrent() < 10.0) {
        m_seqSteps = {
        { 1.20f, 0.030f, 2.0f },
        { 2.85f, 0.100f, 2.0f },
        { 3.30f, 1.000f, 2.0f },
        { 4.25f, 1.200f, 2.0f },
        { 5.10f, 2.000f, 2.0f }
        };
    }
    else {
        m_seqSteps = {
        { 1.20f, 0.03f, 2.0f },
        { 2.85f, 0.10f, 2.0f },
        { 3.30f, 1.00f, 2.0f },
        { 4.25f, 1.20f, 2.0f },
        { 5.10f, 2.00f, 2.0f }
        };
    }
}

void AppUI::refreshPorts() {
    // Save the selected port or take it from the settings
    std::string targetPort = m_lastPortName;
    if (!m_ports.empty() && m_selectedPortIdx >= 0 && m_selectedPortIdx < static_cast<int>(m_ports.size())) {
        targetPort = m_ports[m_selectedPortIdx];
    }

    m_ports = m_serial.getAvailablePorts();
    m_selectedPortIdx = 0;

    // Search for a saved port in a new list
    if (!targetPort.empty()) {
        for (int i = 0; i < static_cast<int>(m_ports.size()); ++i) {
            if (m_ports[i] == targetPort) {
                m_selectedPortIdx = i;
                break;
            }
        }
    }
}

void AppUI::render() {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus;

    ImGui::Begin("KoradWorkspace", nullptr, windowFlags);

    float scale = getUIScale();
    bool connected = m_serial.isConnected();

    float expandedWidth = std::round(310.0f * scale);
    float collapsedWidth = std::round(28.0f * scale);
    float spacing = ImGui::GetStyle().ItemSpacing.x;
    int seqDeltaW = static_cast<int>(expandedWidth - collapsedWidth);

    float rightPanelWidth = m_seqCollapsed ? collapsedWidth : expandedWidth;

    // TODO FIXME Sequence Collapse
    //float availWidth = ImGui::GetContentRegionAvail().x;
    //if (!m_seqCollapsed && rightPanelWidth > availWidth * 0.45f) {
    //    rightPanelWidth = availWidth * 0.45f;
    //}

    // TODO FIXME Left Column
    ImGui::BeginChild("LeftColumn", ImVec2(-rightPanelWidth - spacing, 0.0f), false);
    {
        renderConnectionBar();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (!connected) ImGui::BeginDisabled();

        renderControlPanel();

        ImGui::Spacing();

        renderMemoryPanel();

        if (!connected) ImGui::EndDisabled();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        renderPlots();

        // // TODO FIXME
        //if (m_plotCollapsed) {
        //    if (ImGui::Button("^ TELEMETRY", ImVec2(-1.0f, -1.0f))) {
        //        m_pendingPlotState = false;
        //        m_hasPendingPlotState = true;
        //        m_pendingWindowH = std::max(getMinWindowH(scale), m_expandedWindowH);
        //    }
        //}
        //else {
        //    renderPlots();
        //}
    }
    ImGui::EndChild();

    ImGui::SameLine();

    // TODO FIXME Right Column
    if (m_seqCollapsed) {
        //ImGui::BeginChild("RightColumnCollapsed", ImVec2(0.0f, 0.0f), false);

        //bool seqRunning = m_device.isSequenceRunning();

        //if (seqRunning) {
        //    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
        //    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.47f, 0.78f, 1.0f));
        //    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.8f, 0.37f, 0.62f, 1.0f));

        //    if (ImGui::Button("S\nT\nO\nP", ImVec2(-1.0f, 95.0f * scale))) {
        //        m_device.stopSequence();
        //    }

        //    ImGui::PopStyleColor(3);
        //    ImGui::Spacing();
        //}

        //if (ImGui::Button("<\nS\nE\nQ\nU\nE\nN\nC\nE\nR", ImVec2(-1.0f, -1.0f))) {
        //    m_pendingSeqState = false;
        //    m_hasPendingSeqState = true;
        //    m_pendingWindowW = std::max(getMinWindowW(scale), m_expandedWindowW);
        //}

        //ImGui::EndChild();
    }
    else {
        ImGui::BeginChild("RightColumn", ImVec2(0.0f, 0.0f), false);
        {
            // TODO FIXME
            //if (ImGui::Button(" > ")) {
            //    m_expandedWindowW = static_cast<int>(ImGui::GetMainViewport()->Size.x);
            //    m_pendingSeqState = true;
            //    m_hasPendingSeqState = true;
            //    int targetMinW = static_cast<int>(std::round((960.0f - 342.0f) * scale));
            //    m_pendingWindowW = std::max(targetMinW, m_expandedWindowW - seqDeltaW);
            //}

            ImGui::SameLine();
            ImGui::AlignTextToFramePadding();
            ImGui::Text("SEQUENCER");

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (!connected) ImGui::BeginDisabled();

            renderSequencePanel();

            if (!connected) ImGui::EndDisabled();
        }

        ImGui::EndChild();
    }

    renderFileDialogs();

    ImGui::End();
}

void AppUI::renderConnectionBar() {
    bool connected = m_serial.isConnected();
    if (connected) ImGui::BeginDisabled();

    float scale = getUIScale();

    const char* currentPort = m_ports.empty() ? "No ports found" : m_ports[m_selectedPortIdx].c_str();
    ImGui::SetNextItemWidth(150 * scale);

    if (ImGui::BeginCombo("##Port", currentPort)) {
        if (ImGui::IsWindowAppearing()) refreshPorts();

        for (int i = 0; i < static_cast<int>(m_ports.size()); ++i) {
            bool isSelected = (m_selectedPortIdx == i);

            if (ImGui::Selectable(m_ports[i].c_str(), isSelected)) m_selectedPortIdx = i;

            if (isSelected) ImGui::SetItemDefaultFocus();
        }

        ImGui::Separator();
        if (ImGui::Selectable("Refresh ports")) refreshPorts();

        ImGui::EndCombo();
    }

    if (connected) ImGui::EndDisabled();

    ImGui::SameLine();
    if (!connected) {
        if (ImGui::Button("Connect") && !m_ports.empty()) {
            if (m_serial.connect(m_ports[m_selectedPortIdx])) {
                m_device.startPolling();
            }
        }
    }
    else {
        if (ImGui::Button("Disconnect")) {
            m_device.shutdown();
            m_serial.disconnect();
        }
    }

    ImGui::SameLine();
    ImGui::TextDisabled(" | %s", m_device.getDeviceIdentity().c_str());
}

void AppUI::renderControlPanel() {
    if (m_device.consumeSetpointsDirty()) {
        m_targetVoltage = m_device.getTargetVoltage();
        m_targetCurrent = m_device.getTargetCurrent();
        m_ovpEnabled = m_device.isOvpEnabled();
        m_ocpEnabled = m_device.isOcpEnabled();
    }

    bool seqActive = m_device.isSequenceRunning();
    if (seqActive) ImGui::BeginDisabled();

    float scale = getUIScale();

    // Left block
    ImGui::BeginGroup();

    if (m_bigFont) ImGui::PushFont(m_bigFont);
    ImGui::TextColored(colVoltage, "%.2f V", m_device.getMeasuredVoltage());
    ImGui::SameLine(110 * scale);
    if (m_device.getMaxCurrent() < 10.0) {
        ImGui::TextColored(colCurrent, "%.3f A", m_device.getMeasuredCurrent());
    }
    else {
        ImGui::TextColored(colCurrent, "%.2f A", m_device.getMeasuredCurrent());
    }
    ImGui::SameLine(220 * scale);
    ImGui::TextColored(colPower, "%.2f W", m_device.getMeasuredPower());
    if (m_bigFont) ImGui::PopFont();

    bool outOn = m_device.isOutputEnabled();
    if (outOn) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.47f, 0.78f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.8f, 0.37f, 0.62f, 1.0f));
        if (ImGui::Button("ON", ImVec2(136 * scale, 44 * scale))) m_device.setOutput(false);
        ImGui::PopStyleColor(3);
    }
    else {
        if (ImGui::Button("OFF", ImVec2(136 * scale, 44 * scale))) m_device.setOutput(true);
    }

    ImGui::SameLine(200 * scale);
    ImGui::BeginGroup();

    if (m_device.isConstantCurrent()) {
        ImGui::TextColored(ImVec4(0.3f, 0.8f, 1.0f, 1.0f), "[CC]");
        ImGui::Text("[CV]");
    }
    else {
        ImGui::Text("[CC]");
        ImGui::TextColored(ImVec4(0.3f, 0.8f, 1.0f, 1.0f), "[CV]");
    }

    ImGui::EndGroup();
    ImGui::EndGroup();

    ImGui::SameLine(360 * scale);

    // Right block
    ImGui::BeginGroup();
    float maxV = m_device.getMaxVoltage();
    float maxI = m_device.getMaxCurrent();

    ImGui::SetNextItemWidth(115 * scale);
    if (ImGui::InputFloat("V##setV", &m_targetVoltage, 0.1f, 1.0f, "%.2f")) {
        m_targetVoltage = std::clamp(m_targetVoltage, 0.0f, maxV);
    }
    ImGui::SameLine();
    if (ImGui::Button("Set##V")) m_device.setVoltage(m_targetVoltage);

    ImGui::SetNextItemWidth(115 * scale);
    if (m_device.getMaxCurrent() < 10.0) {
        if (ImGui::InputFloat("A##setI", &m_targetCurrent, 0.05f, 0.5f, "%.3f")) {
            m_targetCurrent = std::clamp(m_targetCurrent, 0.0f, maxI);
        }
    }
    else {
        if (ImGui::InputFloat("A##setI", &m_targetCurrent, 0.5f, 1.0f, "%.2f")) {
            m_targetCurrent = std::clamp(m_targetCurrent, 0.0f, maxI);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Set##I")) m_device.setCurrent(m_targetCurrent);

    if (ImGui::Checkbox("OVP", &m_ovpEnabled)) m_device.setOVP(m_ovpEnabled);
    ImGui::SameLine();
    if (ImGui::Checkbox("OCP", &m_ocpEnabled)) m_device.setOCP(m_ocpEnabled);
    ImGui::EndGroup();

    if (seqActive) ImGui::EndDisabled();
}

void AppUI::renderMemoryPanel() {
    if (m_device.isSequenceRunning()) ImGui::BeginDisabled();

    for (int i = 1; i <= 5; ++i) {
        ImGui::PushID(i);
        if (ImGui::Button(("M" + std::to_string(i)).c_str())) {
            m_device.recallMemory(i);
        }

        ImGui::SameLine(0.0f, 5.0f);
        if (ImGui::Button(("Save " + std::to_string(i)).c_str())) {
            m_device.saveMemory(i);
        }

        if (i < 5) {
            ImGui::SameLine();
            ImGui::TextDisabled(" | ");
            ImGui::SameLine();
        }
        ImGui::PopID();
    }

    if (m_device.isSequenceRunning()) ImGui::EndDisabled();
}

void AppUI::renderSequencePanel() {
    bool running = m_device.isSequenceRunning();
    float scale = getUIScale();

    if (!running) {
        if (ImGui::Button("Start")) {
            m_device.startSequence(m_seqSteps, m_seqLoop);
        }
    }
    else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.47f, 0.78f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.8f, 0.37f, 0.62f, 1.0f));
        if (ImGui::Button("Stop")) {
            m_device.stopSequence();
        }
        ImGui::PopStyleColor(3);
    }

    if (running) ImGui::BeginDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Save")) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        config.fileName = "sequence_profile.csv";
        config.flags = ImGuiFileDialogFlags_ConfirmOverwrite;
        ImGuiFileDialog::Instance()->OpenDialog("SaveSeqDlg", "Save Sequence Profile", ".csv", config);
    }

    ImGui::SameLine();
    if (ImGui::Button("Load")) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        ImGuiFileDialog::Instance()->OpenDialog("LoadSeqDlg", "Load Sequence Profile", ".csv,.*", config);
    }

    ImGui::SameLine();
    if (ImGui::Button("Add Step")) {
        if (m_device.getMaxCurrent() < 10.0) {
            m_seqSteps.push_back({ 2.00f, 0.200f, 2.0f });
        }
        else {
            m_seqSteps.push_back({ 2.00f, 0.20f, 2.0f });
        }
    }

    ImGui::SameLine();
    ImGui::Checkbox("Loop", &m_seqLoop);

    if (!m_seqStatus.empty()) {
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "%s", m_seqStatus.c_str());
    }

    float maxV = m_device.getMaxVoltage();
    float maxI = m_device.getMaxCurrent();

    if (ImGui::BeginTable("SeqTable", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY, ImVec2(0.0f, -1.0f))) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 32 * scale);
        ImGui::TableSetupColumn("V");
        ImGui::TableSetupColumn("A");
        ImGui::TableSetupColumn("Time(s)");
        ImGui::TableSetupColumn("##ClearCol", ImGuiTableColumnFlags_WidthFixed, 32 * scale);

        ImGui::TableNextRow(ImGuiTableRowFlags_Headers);
        for (int col = 0; col < 5; ++col) {
            ImGui::TableSetColumnIndex(col);
            if (col == 4) {
                ImGui::PushID("ClearAllHeader");
                ImGui::SetNextItemWidth(-1);
                if (ImGui::Button("CLR")) {
                    m_seqSteps = { { 0.00f, 0.000f, 1.0f } };
                }
                ImGui::PopID();
            }
            else {
                ImGui::TableHeader(ImGui::TableGetColumnName(col));
            }
        }

        int activeStep = m_device.getCurrentSequenceStep();
        for (int i = 0; i < static_cast<int>(m_seqSteps.size()); ++i) {
            ImGui::TableNextRow();
            if (running && activeStep == i) {
                ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(ImVec4(0.2f, 0.5f, 0.2f, 0.75f)));
            }

            ImGui::PushID(i);
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", i + 1);

            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(-1);
            ImGui::InputFloat("##V", &m_seqSteps[i].voltage, 0, 0, "%.2f");
            m_seqSteps[i].voltage = std::clamp(m_seqSteps[i].voltage, 0.0f, maxV);

            ImGui::TableSetColumnIndex(2);
            ImGui::SetNextItemWidth(-1);
            if (maxI < 10.0) {
                ImGui::InputFloat("##I", &m_seqSteps[i].current, 0, 0, "%.3f");
            }
            else {
                ImGui::InputFloat("##I", &m_seqSteps[i].current, 0, 0, "%.2f");
            }
            m_seqSteps[i].current = std::clamp(m_seqSteps[i].current, 0.0f, maxI);

            ImGui::TableSetColumnIndex(3);
            ImGui::SetNextItemWidth(-1);
            ImGui::InputFloat("##D", &m_seqSteps[i].duration, 0, 0, "%.1f");
            if (m_seqSteps[i].duration < 0.2f) m_seqSteps[i].duration = 0.2f;

            ImGui::TableSetColumnIndex(4);
            if (ImGui::Button("X", ImVec2(-1, 0)) && m_seqSteps.size() > 1) {
                m_seqSteps.erase(m_seqSteps.begin() + i);
                ImGui::PopID();
                break;
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    if (running) ImGui::EndDisabled();
}

void AppUI::renderPlots() {
    bool connected = m_serial.isConnected();
    if (!connected) ImGui::BeginDisabled();

    float scale = getUIScale();

    if (ImGui::Button("Clear")) {
        m_device.clearHistory();
        m_exportStatus.clear();
    }

    ImGui::SameLine();
    if (ImGui::Button("Export")) {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm localTm{};
#ifdef _WIN32
        localtime_s(&localTm, &t);
#else
        localtime_r(&t, &localTm);
#endif
        char defaultName[64];
        std::strftime(defaultName, sizeof(defaultName), "korad_log_%Y-%m-%d_%H-%M-%S.csv", &localTm);

        IGFD::FileDialogConfig config;
        config.path = ".";
        config.fileName = defaultName;
        config.flags = ImGuiFileDialogFlags_ConfirmOverwrite;
        ImGuiFileDialog::Instance()->OpenDialog("ExportCsvDlg", "Export Telemetry CSV", ".csv", config);
    }

    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &m_autoScroll);

    if (!m_exportStatus.empty()) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "%s", m_exportStatus.c_str());
    }

    uint64_t currentVersion = m_device.getHistoryVersion();
    if (currentVersion != m_lastPlotVersion) {
        m_device.copyHistoryTo(m_plotCache);
        m_lastPlotVersion = currentVersion;
    }

    const auto& times = m_plotCache.times;
    const auto& volts = m_plotCache.volts;
    const auto& amps = m_plotCache.amps;
    const auto& watts = m_plotCache.watts;

    if (ImPlot::BeginPlot("Telemetry", ImVec2(-1, -1), ImPlotFlags_NoMouseText)) {
        ImPlot::SetupAxis(ImAxis_X1, "Time (s)");
        ImPlot::SetupAxis(ImAxis_Y1, "Power (W)");
        ImPlot::SetupAxis(ImAxis_Y2, "Voltage (V)", ImPlotAxisFlags_AuxDefault);
        ImPlot::SetupAxis(ImAxis_Y3, "Current (A)", ImPlotAxisFlags_AuxDefault);

        ImPlot::SetupAxisLimitsConstraints(ImAxis_X1, 0.0, INFINITY);
        ImPlot::SetupAxisLimitsConstraints(ImAxis_Y1, 0.0, INFINITY);
        ImPlot::SetupAxisLimitsConstraints(ImAxis_Y2, 0.0, INFINITY);
        ImPlot::SetupAxisLimitsConstraints(ImAxis_Y3, 0.0, INFINITY);

        double currentTime = times.empty() ? 0.0 : times.back();
        double minX = (currentTime > 20.0) ? (currentTime - 20.0) : 0.0;
        double maxX = (currentTime > 20.0) ? currentTime : 20.0;

        ImPlotCond xCond = m_autoScroll ? ImGuiCond_Always : ImGuiCond_Once;
        ImPlot::SetupAxisLimits(ImAxis_X1, minX, maxX, xCond);

        double maxV = m_device.getMaxVoltage();
        double maxI = m_device.getMaxCurrent();
        double maxP = m_device.getMaxPower();

        ImPlot::SetupAxisLimits(ImAxis_Y1, 0, maxP * 1.02, ImGuiCond_Once); // W
        ImPlot::SetupAxisLimits(ImAxis_Y2, 0, maxV + 1.0, ImGuiCond_Once);  // V
        ImPlot::SetupAxisLimits(ImAxis_Y3, 0, maxI + 0.2, ImGuiCond_Once); // A

        if (m_autoScroll && ImPlot::IsPlotHovered() &&
            (ImGui::IsMouseDragging(ImGuiMouseButton_Left))) {
            m_autoScroll = false;
        }

        if (!times.empty()) {
            int count = static_cast<int>(times.size());

            float lineThickness = 2.0f * scale;

            ImPlot::SetAxes(ImAxis_X1, ImAxis_Y1);
            ImPlot::SetNextLineStyle(colPower, lineThickness);
            ImPlot::PlotLine("Power (W)", times.data(), watts.data(), count);

            ImPlot::SetAxes(ImAxis_X1, ImAxis_Y2);
            ImPlot::SetNextLineStyle(colVoltage, lineThickness);
            ImPlot::PlotLine("Voltage (V)", times.data(), volts.data(), count);

            ImPlot::SetAxes(ImAxis_X1, ImAxis_Y3);
            ImPlot::SetNextLineStyle(colCurrent, lineThickness);
            ImPlot::PlotLine("Current (A)", times.data(), amps.data(), count);

            if (ImPlot::IsPlotHovered()) {
                ImPlotPoint mouse = ImPlot::GetPlotMousePos();

                auto it = std::lower_bound(times.begin(), times.end(), mouse.x);
                size_t idx = std::distance(times.begin(), it);

                if (idx >= times.size()) {
                    idx = times.size() - 1;
                }
                else if (idx > 0 && std::fabs(times[idx - 1] - mouse.x) < std::fabs(times[idx] - mouse.x)) {
                    idx = idx - 1;
                }

                ImDrawList* drawList = ImPlot::GetPlotDrawList();
                ImVec2 plotPos = ImPlot::GetPlotPos();
                ImVec2 plotSize = ImPlot::GetPlotSize();

                ImPlot::SetAxes(ImAxis_X1, ImAxis_Y1);
                ImVec2 ptP = ImPlot::PlotToPixels(times[idx], watts[idx]);

                drawList->AddLine(
                    ImVec2(ptP.x, plotPos.y),
                    ImVec2(ptP.x, plotPos.y + plotSize.y),
                    IM_COL32(255, 255, 255, 140),
                    1.5f
                );

                float r = 4.0f * scale;
                drawList->AddCircleFilled(ptP, r, ImGui::ColorConvertFloat4ToU32(colPower)); // W

                ImPlot::SetAxes(ImAxis_X1, ImAxis_Y2);
                ImVec2 ptV = ImPlot::PlotToPixels(times[idx], volts[idx]);
                drawList->AddCircleFilled(ptV, r, ImGui::ColorConvertFloat4ToU32(colVoltage)); // V

                ImPlot::SetAxes(ImAxis_X1, ImAxis_Y3);
                ImVec2 ptI = ImPlot::PlotToPixels(times[idx], amps[idx]);
                drawList->AddCircleFilled(ptI, r, ImGui::ColorConvertFloat4ToU32(colCurrent)); // A

                ImGui::BeginTooltip();
                ImGui::Text("Time: %.2f s", times[idx]);
                ImGui::Separator();
                ImGui::TextColored(colPower, "P: %.2f W", watts[idx]);
                ImGui::TextColored(colVoltage, "V: %.2f V", volts[idx]);
                if (m_device.getMaxCurrent() < 10.0)
                {
                    ImGui::TextColored(colCurrent, "C: %.3f A", amps[idx]);
                }
                else {
                    ImGui::TextColored(colCurrent, "C: %.2f A", amps[idx]);
                }
                ImGui::EndTooltip();
            }
        }

        ImPlot::EndPlot();
    }

    if (!connected) ImGui::EndDisabled();
}

bool AppUI::saveSequenceToCSV(const std::filesystem::path& filepath) const {
    if (m_seqSteps.empty() || filepath.empty()) return false;

    std::ofstream file(filepath);
    if (!file.is_open()) return false;

    file << "Voltage_V,Current_A,Duration_s\n";
    char buf[128];
    for (const auto& step : m_seqSteps) {
        int len = 0;

        if (m_device.getMaxCurrent() < 10.0) {
            len = std::snprintf(buf, sizeof(buf), "%.2f,%.3f,%.2f\n",
                step.voltage, step.current, step.duration);
        }
        else {
            len = std::snprintf(buf, sizeof(buf), "%.2f,%.2f,%.2f\n",
                step.voltage, step.current, step.duration);
        }

        if (len > 0) {
            file.write(buf, len);
        }
    }

    return true;
}

bool AppUI::loadSequenceFromCSV(const std::filesystem::path& filepath) {
    if (filepath.empty()) return false;

    std::ifstream file(filepath);
    if (!file.is_open()) return false;

    std::vector<SequenceStep> loadedSteps;
    std::string line;
    float maxV = m_device.getMaxVoltage();
    float maxI = m_device.getMaxCurrent();

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (std::isalpha(static_cast<unsigned char>(line[0]))) continue;

        std::replace(line.begin(), line.end(), ';', ',');

        std::stringstream ss(line);
        std::string vStr, iStr, dStr;

        if (std::getline(ss, vStr, ',') &&
            std::getline(ss, iStr, ',') &&
            std::getline(ss, dStr, ',')) {
            try {
                SequenceStep step;
                step.voltage = std::clamp(std::stof(vStr), 0.0f, maxV);
                step.current = std::clamp(std::stof(iStr), 0.0f, maxI);
                step.duration = std::max(0.2f, std::stof(dStr));
                loadedSteps.push_back(step);
            }
            catch (...) {}
        }
    }

    if (loadedSteps.empty()) return false;

    m_seqSteps = std::move(loadedSteps);

    return true;
}

void AppUI::renderFileDialogs() {
    float scale = getUIScale();
    ImVec2 minSize(520.0f * scale, 340.0f * scale);
    ImVec2 maxSize(900.0f * scale, 650.0f * scale);

    // Sequence save
    if (ImGuiFileDialog::Instance()->Display("SaveSeqDlg", ImGuiWindowFlags_NoCollapse, minSize, maxSize)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::filesystem::path filePath = std::filesystem::u8path(ImGuiFileDialog::Instance()->GetFilePathName());
            if (saveSequenceToCSV(filePath)) {
                auto u8 = filePath.filename().u8string();
                m_seqStatus = "Saved: " + std::string(u8.begin(), u8.end());
            }
            else {
                m_seqStatus = "Save error!";
            }
        }
        ImGuiFileDialog::Instance()->Close();
    }

    // Sequence load
    if (ImGuiFileDialog::Instance()->Display("LoadSeqDlg", ImGuiWindowFlags_NoCollapse, minSize, maxSize)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::filesystem::path filePath = std::filesystem::u8path(ImGuiFileDialog::Instance()->GetFilePathName());
            if (loadSequenceFromCSV(filePath)) {
                m_seqStatus = "Loaded (" + std::to_string(m_seqSteps.size()) + " steps)";
            }
            else {
                m_seqStatus = "Load error!";
            }
        }
        ImGuiFileDialog::Instance()->Close();
    }

    // CSV export
    if (ImGuiFileDialog::Instance()->Display("ExportCsvDlg", ImGuiWindowFlags_NoCollapse, minSize, maxSize)) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            std::filesystem::path filePath = std::filesystem::u8path(ImGuiFileDialog::Instance()->GetFilePathName());
            if (m_device.exportToCSV(filePath)) {
                auto u8 = filePath.filename().u8string();
                m_exportStatus = "Saved: " + std::string(u8.begin(), u8.end());
            }
            else {
                m_exportStatus = "Export failed (no data or file error)";
            }
        }
        ImGuiFileDialog::Instance()->Close();
    }
}

void AppUI::loadSettings(float dpiScale, const std::string& filename) {
    m_savedWindowW = static_cast<int>(1080.0f * dpiScale);
    m_savedWindowH = static_cast<int>(680.0f * dpiScale);
    m_expandedWindowW = m_savedWindowW;
    m_expandedWindowH = m_savedWindowH;

    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        try {
            if (key == "last_port")            m_lastPortName = val;
            else if (key == "seq_collapsed")   m_seqCollapsed = (std::stoi(val) != 0);
            else if (key == "plot_collapsed")  m_plotCollapsed = (std::stoi(val) != 0);
            else if (key == "window_w")        m_savedWindowW = std::stoi(val);
            else if (key == "window_h")        m_savedWindowH = std::stoi(val);
            else if (key == "expanded_win_w")  m_expandedWindowW = std::stoi(val);
            else if (key == "expanded_win_h")  m_expandedWindowH = std::stoi(val);
        }
        catch (...) {}
    }

    m_savedWindowW = std::max(getMinWindowW(dpiScale), m_savedWindowW);
    m_savedWindowH = std::max(getMinWindowH(dpiScale), m_savedWindowH);

    refreshPorts();
}

void AppUI::saveSettings(SDL_Window* window, const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    std::string currentPort = m_lastPortName;
    if (!m_ports.empty() && m_selectedPortIdx >= 0 && m_selectedPortIdx < static_cast<int>(m_ports.size())) {
        currentPort = m_ports[m_selectedPortIdx];
    }

    int w = m_savedWindowW;
    int h = m_savedWindowH;
    if (window) {
        SDL_GetWindowSize(window, &w, &h);
    }

    int expW = m_seqCollapsed ? m_expandedWindowW : w;
    int expH = m_plotCollapsed ? m_expandedWindowH : h;

    file << "last_port=" << currentPort << "\n";
    file << "seq_collapsed=" << (m_seqCollapsed ? 1 : 0) << "\n";
    file << "plot_collapsed=" << (m_plotCollapsed ? 1 : 0) << "\n";
    file << "window_w=" << w << "\n";
    file << "window_h=" << h << "\n";
    file << "expanded_win_w=" << expW << "\n";
    file << "expanded_win_h=" << expH << "\n";
}

int AppUI::consumePendingWindowWidth() {
    int w = m_pendingWindowW;
    m_pendingWindowW = 0;

    return w;
}

int AppUI::consumePendingWindowHeight() {
    int h = m_pendingWindowH;
    m_pendingWindowH = 0;

    return h;
}

int AppUI::getMinWindowW(float dpiScale) const {
    float baseW = m_seqCollapsed ? (960.0f - 342.0f) : 900.0f;

    return static_cast<int>(std::round(baseW * dpiScale));
}

int AppUI::getMinWindowH(float dpiScale) const {
    float baseH = m_plotCollapsed ? 210.0f : 500.0f;

    return static_cast<int>(baseH * dpiScale);
}

void AppUI::onScaleChanged(float scaleRatio) {
    if (scaleRatio > 0.0f) {
        m_expandedWindowW = static_cast<int>(m_expandedWindowW * scaleRatio);
        m_expandedWindowH = static_cast<int>(m_expandedWindowH * scaleRatio);
    }
}

void AppUI::applyPendingPanelStates() {
    if (m_hasPendingSeqState) {
        m_seqCollapsed = m_pendingSeqState;
        m_hasPendingSeqState = false;
    }

    if (m_hasPendingPlotState) {
        m_plotCollapsed = m_pendingPlotState;
        m_hasPendingPlotState = false;
    }
}
