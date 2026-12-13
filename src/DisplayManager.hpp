#pragma once
#include <SDL.h>

#include "imgui.h"
#include "imgui_impl_opengl3.h"

class DisplayManager {
public:
    explicit DisplayManager(SDL_Window* window);

    void init(ImFont*& outBigFont);
    bool updateScaleIfNeeded(ImFont*& outBigFont);
    float getCurrentScale() const { return m_currentDpiScale; }

private:
    float calculateDpiScale() const;
    float calculateRetinaScale() const;
    void applyScale(float dpiScale, float retinaScale, ImFont*& outBigFont, bool resizeWindow);

    SDL_Window* m_window;
    float m_currentDpiScale = 1.0f;
    float m_currentRetinaScale = 1.0f;
    int m_lastDisplayIndex = -1;
};
