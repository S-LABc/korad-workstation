#pragma once
#include "imgui.h"

inline void ApplyAmethystTheme() {
    ImGuiStyle& style = ImGui::GetStyle();

    style.Alpha = 1.0f;
    style.WindowRounding = 0.0f;
    style.ChildRounding = 3.0f;
    style.FrameRounding = 3.0f;
    style.PopupRounding = 3.0f;
    style.ScrollbarRounding = 9.0f;
    style.GrabRounding = 3.0f;
    style.TabRounding = 3.0f;

    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.PopupBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.TabBorderSize = 0.0f;

    style.ScrollbarSize = 13.0f;
    style.GrabMinSize = 10.0f;
    style.IndentSpacing = 21.0f;
    style.LogSliderDeadzone = 4.0f;

    style.WindowPadding = ImVec2(8.0f, 8.0f);
    style.FramePadding = ImVec2(5.0f, 3.0f);
    style.CellPadding = ImVec2(6.0f, 4.0f);
    style.ItemSpacing = ImVec2(6.0f, 4.0f);
    style.ItemInnerSpacing = ImVec2(6.0f, 4.0f);
    style.TouchExtraPadding = ImVec2(0.0f, 0.0f);

    // ImGui 1.90.4
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = ImVec4(0.920f, 0.900f, 0.950f, 1.000f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.550f, 0.500f, 0.600f, 1.000f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.090f, 0.070f, 0.120f, 1.000f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.110f, 0.090f, 0.140f, 1.000f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.090f, 0.070f, 0.120f, 0.960f);
    colors[ImGuiCol_Border] = ImVec4(0.250f, 0.200f, 0.350f, 0.800f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.000f, 0.000f, 0.000f, 0.000f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.150f, 0.120f, 0.220f, 1.000f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.250f, 0.200f, 0.380f, 1.000f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.350f, 0.250f, 0.550f, 1.000f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.120f, 0.090f, 0.180f, 1.000f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.200f, 0.140f, 0.320f, 1.000f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.070f, 0.050f, 0.100f, 1.000f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.120f, 0.090f, 0.180f, 1.000f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.070f, 0.050f, 0.100f, 1.000f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.250f, 0.200f, 0.350f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.350f, 0.300f, 0.500f, 1.000f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.450f, 0.400f, 0.650f, 1.000f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.650f, 0.450f, 0.950f, 1.000f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.500f, 0.350f, 0.750f, 1.000f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.650f, 0.450f, 0.950f, 1.000f);
    colors[ImGuiCol_Button] = ImVec4(0.250f, 0.200f, 0.400f, 1.000f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.380f, 0.280f, 0.620f, 1.000f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.500f, 0.350f, 0.800f, 1.000f);
    colors[ImGuiCol_Header] = ImVec4(0.250f, 0.200f, 0.400f, 1.000f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.380f, 0.280f, 0.620f, 1.000f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.500f, 0.350f, 0.800f, 1.000f);
    colors[ImGuiCol_Separator] = ImVec4(0.390f, 0.390f, 0.390f, 0.620f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.140f, 0.440f, 0.800f, 0.780f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.140f, 0.440f, 0.800f, 1.000f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.350f, 0.350f, 0.350f, 0.170f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.260f, 0.590f, 0.980f, 0.670f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.260f, 0.590f, 0.980f, 0.950f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.380f, 0.280f, 0.620f, 1.000f);
    colors[ImGuiCol_Tab] = ImVec4(0.150f, 0.120f, 0.250f, 1.000f);
    colors[ImGuiCol_TabActive] = ImVec4(0.280f, 0.200f, 0.450f, 1.000f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.100f, 0.080f, 0.150f, 1.000f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.150f, 0.120f, 0.250f, 1.000f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.390f, 0.390f, 0.390f, 1.000f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.000f, 0.430f, 0.350f, 1.000f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.900f, 0.700f, 0.000f, 1.000f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.000f, 0.450f, 0.000f, 1.000f);
    colors[ImGuiCol_TableHeaderBg] = ImVec4(0.180f, 0.150f, 0.280f, 1.000f);
    colors[ImGuiCol_TableBorderStrong] = ImVec4(0.250f, 0.200f, 0.400f, 1.000f);
    colors[ImGuiCol_TableBorderLight] = ImVec4(0.200f, 0.150f, 0.300f, 1.000f);
    colors[ImGuiCol_TableRowBg] = ImVec4(0.000f, 0.000f, 0.000f, 0.000f);
    colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.000f, 1.000f, 1.000f, 0.040f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.500f, 0.350f, 0.800f, 0.350f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(0.800f, 0.650f, 1.000f, 0.950f);
    colors[ImGuiCol_NavHighlight] = ImVec4(0.600f, 0.450f, 0.900f, 1.000f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(0.700f, 0.700f, 0.700f, 0.700f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.200f, 0.200f, 0.200f, 0.200f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.200f, 0.200f, 0.200f, 0.350f);
}
