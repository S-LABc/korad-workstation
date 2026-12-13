#include <SDL.h>
#include <SDL_opengl.h>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl3.h"
#include "implot.h"

#include "DisplayManager.hpp"
#include "SerialManager.hpp"
#include "KoradDevice.hpp"
#include "AppUI.hpp"

int main(int, char**) {
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) return -1;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);

    SDL_Window* window = SDL_CreateWindow(
        "Korad Workstation",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1080, 680,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr; // Disable imgui.ini

    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init("#version 150");

    ImFont* bigFont = nullptr;
    DisplayManager displayManager(window);
    displayManager.init(bigFont);

    SerialManager serialManager;
    KoradDevice koradDevice(serialManager);
    AppUI appUI(serialManager, koradDevice, bigFont);

    appUI.loadSettings(displayManager.getCurrentScale());
    float initScale = displayManager.getCurrentScale();
    SDL_SetWindowMinimumSize(window, appUI.getMinWindowW(initScale), appUI.getMinWindowH(initScale));
    SDL_SetWindowSize(window, appUI.getSavedWindowW(), appUI.getSavedWindowH());
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

    float lastScale = displayManager.getCurrentScale();
    bool isRendering = false;

    auto renderFrame = [&]() {
        if (isRendering) return;
        isRendering = true;

        // Check DPI change
        if (displayManager.updateScaleIfNeeded(bigFont)) {
            appUI.setBigFont(bigFont);

            float newScale = displayManager.getCurrentScale();
            float ratio = (lastScale > 0.0f) ? (newScale / lastScale) : 1.0f;
            lastScale = newScale;

            appUI.onScaleChanged(ratio);

            SDL_SetWindowMinimumSize(
                window,
                appUI.getMinWindowW(newScale),
                appUI.getMinWindowH(newScale)
            );
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        appUI.render();

        ImGui::Render();

        int drawW = 0, drawH = 0;
        SDL_GL_GetDrawableSize(window, &drawW, &drawH);
        glViewport(0, 0, drawW, drawH);

        glClearColor(0.10f, 0.10f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(window);

        isRendering = false;
        };

    auto eventWatcher = [](void* userdata, SDL_Event* event) -> int {
        if (event->type == SDL_WINDOWEVENT &&
            (event->window.event == SDL_WINDOWEVENT_EXPOSED ||
                event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED)) {
            auto* renderFunc = static_cast<decltype(renderFrame)*>(userdata);
            (*renderFunc)();
        }
        return 0;
        };
    SDL_AddEventWatch(eventWatcher, &renderFrame);

    // Main loop
    bool done = false;
    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) done = true;
        }

        renderFrame();

        int targetW = appUI.consumePendingWindowWidth();
        int targetH = appUI.consumePendingWindowHeight();

        if (targetW > 0 || targetH > 0) {
            appUI.applyPendingPanelStates();

            float scale = displayManager.getCurrentScale();
            int minW = appUI.getMinWindowW(scale);
            int minH = appUI.getMinWindowH(scale);

            SDL_SetWindowMinimumSize(window, minW, minH);

            int curW = 0, curH = 0;
            SDL_GetWindowSize(window, &curW, &curH);

            int newW = (targetW > 0) ? std::max(minW, targetW) : curW;
            int newH = (targetH > 0) ? std::max(minH, targetH) : curH;
            SDL_SetWindowSize(window, newW, newH);
        }
    }

    SDL_DelEventWatch(eventWatcher, &renderFrame);

    appUI.saveSettings(window);
    koradDevice.shutdown();
    serialManager.disconnect();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
