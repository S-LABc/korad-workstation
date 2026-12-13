#include <cmath>

#include "DisplayManager.hpp"
#include "Theme.hpp"
#include "RobotoMediumFont.hpp" 

DisplayManager::DisplayManager(SDL_Window* window) : m_window(window) {
    m_lastDisplayIndex = SDL_GetWindowDisplayIndex(m_window);
    m_currentDpiScale = calculateDpiScale();
    m_currentRetinaScale = calculateRetinaScale();
}

float DisplayManager::calculateDpiScale() const {
    int displayIdx = SDL_GetWindowDisplayIndex(m_window);

    if (displayIdx < 0) displayIdx = 0;

    float ddpi = 0.0f;
    float scale = 1.0f;

    if (SDL_GetDisplayDPI(displayIdx, &ddpi, nullptr, nullptr) == 0 && ddpi > 0.0f) {
#ifdef __APPLE__
        scale = ddpi / 72.0f;
#else
        scale = ddpi / 96.0f;
#endif
    }

    return (scale < 1.0f) ? 1.0f : scale;
}

float DisplayManager::calculateRetinaScale() const {
    int winW = 0, winH = 0, drawW = 0, drawH = 0;

    SDL_GetWindowSize(m_window, &winW, &winH);
    SDL_GL_GetDrawableSize(m_window, &drawW, &drawH);

    return (winW > 0) ? (static_cast<float>(drawW) / static_cast<float>(winW)) : 1.0f;
}

void DisplayManager::init(ImFont*& outBigFont) {
    m_currentDpiScale = 1.0f;
    applyScale(calculateDpiScale(), calculateRetinaScale(), outBigFont, true);
}

bool DisplayManager::updateScaleIfNeeded(ImFont*& outBigFont) {
    float newDpi = calculateDpiScale();
    float newRetina = calculateRetinaScale();

    if (std::fabs(newDpi - m_currentDpiScale) > 0.01f ||
        std::fabs(newRetina - m_currentRetinaScale) > 0.01f) {
        applyScale(newDpi, newRetina, outBigFont, false); // For Windows

        return true;
    }

    return false;
}

void DisplayManager::applyScale(float newDpi, float newRetina, ImFont*& outBigFont, bool resizeWindow) {
    if (resizeWindow && m_currentDpiScale > 0.0f) {
        int w = 0, h = 0;
        SDL_GetWindowSize(m_window, &w, &h);
        float ratio = newDpi / m_currentDpiScale;
        SDL_SetWindowSize(m_window, static_cast<int>(w * ratio), static_cast<int>(h * ratio));
    }

    m_currentDpiScale = newDpi;
    m_currentRetinaScale = newRetina;

    ImGuiStyle& style = ImGui::GetStyle();
    style = ImGuiStyle();
    ApplyAmethystTheme();
    //ImGui::StyleColorsDark();
    style.ScaleAllSizes(m_currentDpiScale);

    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();

    ImFontConfig fontCfg;
    fontCfg.FontDataOwnedByAtlas = false;

    float rasterScale = m_currentDpiScale * m_currentRetinaScale;

    ImFont* mainFont = io.Fonts->AddFontFromMemoryTTF(
        const_cast<unsigned char*>(RobotoMedium_ttf),
        sizeof(RobotoMedium_ttf),
        17.0f * rasterScale,
        &fontCfg,
        io.Fonts->GetGlyphRangesCyrillic()
    );

    outBigFont = io.Fonts->AddFontFromMemoryTTF(
        const_cast<unsigned char*>(RobotoMedium_ttf),
        sizeof(RobotoMedium_ttf),
        34.0f * rasterScale,
        &fontCfg,
        io.Fonts->GetGlyphRangesCyrillic()
    );

    if (!mainFont) {
        io.Fonts->AddFontDefault();
        outBigFont = nullptr;
    }

    io.FontGlobalScale = (m_currentRetinaScale > 1.0f) ? (1.0f / m_currentRetinaScale) : 1.0f;

    ImGui_ImplOpenGL3_DestroyFontsTexture();
    ImGui_ImplOpenGL3_CreateFontsTexture();
}
