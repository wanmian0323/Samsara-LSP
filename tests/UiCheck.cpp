// Backend-independent checks. GLES textures and blur require a real Android surface.
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include "imgui.h"

constexpr float PI = 3.141592653589793f;
ImVec2 V(float x, float y) {
    return ImVec2(x, y);
}
bool demoScene = true;
ImFont *font, *google, *product, *rock, *rockM, *rockB, *regular, *bold;
void snapshotScene() {
}
void frost(float, float, float, float, float, float = 1) {
}
void potion(float, float, int) {
}
void imageUI(std::string, float, float, float, float, unsigned = 0xffffff, float = 1, float = 0,
             float = 1) {
}
#define SAMSARA_HEADLESS
#include "ui/MenuRenderer.hpp"

void require(bool result, const char* label) {
    if (!result) {
        fprintf(stderr, "FAIL %s\n", label);
        exit(1);
    }
    printf("PASS %s\n", label);
}
void frame(int count = 1) {
    for (int i = 0; i < count; ++i) {
        ImGui::NewFrame();
        render();
        ImGui::Render();
    }
}
void tap(float x, float y, int button = 0) {
    auto& io = ImGui::GetIO();
    io.AddMousePosEvent(x * scale, y * scale);
    io.AddMouseButtonEvent(button, true);
    io.AddMouseButtonEvent(button, false);
    frame(5);
}
int main(int argc, char** argv) {
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = V(1610, 810);
    io.DeltaTime = 1.f / 60;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    font = google = product = rock = rockM = rockB = regular = bold = zhFace = io.Fonts->AddFontDefault();
    root = filesystem::temp_directory_path() /
           ("samsara-check-" + to_string(chrono::steady_clock::now().time_since_epoch().count()));
    filesystem::create_directory(root);
    init();
    setMenuVisible(false);
    require(start < 0, "initial hide preserves first-frame initialization");
    frame(32);
    require(!menu && widgets[0].w > 0, "hidden startup still initializes layout");
    setMenuVisible(true);
    frame(32);
    require(style() == 0 && opacity > .99f, "Opai opens");
    require(!chinese, "English is the default language");
    Setting* languageSetting = nullptr;
    for (auto& setting : gui->items) if (setting.name == "Language") languageSetting = &setting;
    require(languageSetting != nullptr, "language selection lives inside interface settings");
    languageSetting->v = 1;
    frame(2);
    require(chinese, "language selection switches to Chinese");
    require(saveConfiguration(), "language preference saves with configuration");
    languageSetting->v = 0; loadConfiguration(); frame(2);
    require(chinese, "language preference restores");
    tap(60, panels[0].y + 31, 1);
    require(panels[0].rows[0].open && !panels[0].rows[0].on, "hold opens settings without switching");
    tap(60, panels[0].y + 31);
    require(panels[0].rows[0].on, "tap toggles row");
    save(1);
    panels[0].rows[0].on = false;
    persist(1, false);
    require(panels[0].rows[0].on, "preset round trip");
    switchTo(1);
    frame(34);
    tap(W / 2 - 90, H / 2 - 124, 1);
    frame(25);
    require(windows.size() == 1 && windows[0].h == 117, "Modern window");
    query = "瞄准";
    require(match(panels[0].rows[0]), "Chinese search");
    query = "AimAssist";
    require(match(panels[0].rows[0]), "English search");
    switchTo(2);
    frame(30);
    require(style() == 2 && ImGui::GetDrawData()->TotalVtxCount > 1000, "Neverlose layout");
    change(false);
    frame(32);
    require(opacity < .01f, "close transition");
    edit = true;
    frame(12);
    require(ImGui::GetDrawData()->TotalVtxCount > 500, "HUD editor");
    require(gui && any_of(panels[4].rows.begin(), panels[4].rows.end(),
                         [](Row& row) { return &row == gui; }), "UI selector is in Misc");
    for (int selected : {0, 1, 2}) {
        gui->items[1].v = selected;
        frame(32);
        require(style() == selected && menu && !edit, "in-menu style selection opens requested UI");
        require(ImGui::GetDrawData()->TotalVtxCount > 1000, "selected style renders");
    }
    setMenuVisible(false);
    frame(32);
    require(!menu && !edit && !focusSearch, "volume-down state hides menu and editor");
    require(ImGui::GetDrawData()->TotalVtxCount > 500, "HUD keeps rendering while menu is hidden");
    setMenuVisible(true);
    frame(32);
    require(menu, "volume-up state shows menu");
    setMenuVisible(true);
    frame(32);
    require(menu, "repeated show is idempotent");
    setMenuVisible(false);
    setMenuVisible(false);
    require(!menu, "repeated hide stays hidden");
    if (argc > 1 && string(argv[1]) == "--clock-repro") {
        gui->items[1].v = 0;
        setMenuVisible(true);
        frame(32);
        ImGui::DestroyContext();
        ImGui::CreateContext();
        auto& fresh = ImGui::GetIO();
        fresh.IniFilename = nullptr;
        fresh.DisplaySize = V(1610, 810);
        fresh.DeltaTime = 1.f / 60;
        fresh.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
        font = google = product = rock = rockM = rockB = regular = bold = zhFace = fresh.Fonts->AddFontDefault();
        T = 120; start = 0; opacity = 1; zoom = closeZ = 1;
        gui->items[1].v = 0;
        setMenuVisible(false);
        require(start <= uiNow(), "animation uses current context time, not stale frame time");
        frame(1);
        require(isfinite(z) && z > 0 && isfinite(opacity) && isfinite(zoom),
                "context recreation never produces invalid font scale");
        for (int cycle = 0; cycle < 20; ++cycle) {
            float previousTime = T;
            ImGui::DestroyContext();
            ImGui::CreateContext();
            auto& next = ImGui::GetIO();
            next.IniFilename = nullptr;
            next.DisplaySize = V(1610, 810);
            next.DeltaTime = 1.f / 60;
            next.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
            font = google = product = rock = rockM = rockB = regular = bold = zhFace = next.Fonts->AddFontDefault();
            resetUiContextClock();
            setMenuVisible(false);
            frame(1);
            require(T >= previousTime && isfinite(z) && z > 0, "repeated context rebuild has monotonic time");
            setMenuVisible(true);
            gui->items[1].v = cycle % 3;
            frame(3);
            require(isfinite(zoom) && zoom > 0 && isfinite(opacity), "recreated UI animates all styles safely");
        }
    }
    setMenuVisible(true);
    for (int selected : {1, 2, 0}) {
        frame(32);
        gui->items[1].v = selected;
        frame(32);
        require(style() == selected, "in-menu setting switches requested UI");
        setMenuVisible(false);
        frame(1);
        require(opacity > 0 && opacity < 1 && isfinite(zoom), "closing animation renders intermediate frames");
        frame(31);
        require(!menu && hud->on && ImGui::GetDrawData()->TotalVtxCount > 500,
                "all styles preserve HUD when menu is hidden");
        setMenuVisible(true);
        frame(1);
        require(opacity > 0 && opacity < 1 && isfinite(zoom), "opening animation renders intermediate frames");
    }
    // New per-feature setting is present even on rows that previously had no settings.
    for (auto& panel : panels) for (auto& row : panel.rows)
        require(!row.id.empty() && row.items.back().name == "Screen Shortcut", "every feature offers a shortcut");
    Row& quick = panels[0].rows[0];
    quick.items.back().v = 1;
    quick.on = false;
    setMenuVisible(false);
    frame(40);
    require(quickRegions.size() == 1, "shortcut remains visible with main menu hidden");
    auto region = quickRegions[0];
    quickTouch(0, region.x + 4, region.y + 4, 0, 0);
    quickTouch(2, 0, 0, 0, 0);
    require(quick.on && !menu, "shortcut toggles feature without opening menu");
    float oldX = quick.quickX, oldY = quick.quickY;
    quickTouch(0, region.x + 4, region.y + 4, 0, 0);
    quickTouch(1, 0, 0, -30 * scale, 40 * scale);
    quickTouch(2, 0, 0, 0, 0);
    require(quick.on && quick.quickX != oldX && quick.quickY != oldY, "drag moves shortcut without toggling");
    frame(2);
    region = quickRegions[0];
    quickTouch(0, region.x - 10, region.y - 10, 0, 0);
    quickTouch(2, 0, 0, 0, 0);
    require(quick.on, "outside touch does not toggle shortcut");
    for (int selected : {0, 1, 2}) {
        gui->items[1].v = selected;
        frame(40);
        setMenuVisible(false);
        frame(40);
        require(quickRegions.size() == 1 && ImGui::GetDrawData()->TotalVtxCount > 500,
                "shortcut renders in each theme alongside HUD");
    }
    for (float density : {1.f, 2.f, 3.f, 4.f}) {
        screenDensity = density;
        for (ImVec2 viewport : {V(1080, 2400), V(2400, 1080), V(3392, 2400)}) {
            ImGui::GetIO().DisplaySize = viewport;
            setMenuVisible(false);
            frame(40);
            require(quickRegions.size() == 1 && abs(quickRegions[0].w / density - 72) < .01f
                    && abs(quickRegions[0].h / density - 26) < .01f,
                    "compact shortcut keeps density-independent size on phone and tablet");
            require(scale > 0 && scale <= min(viewport.x / 852, viewport.y / 432),
                    "UI automatically fits phone and tablet viewport");
        }
    }
    screenDensity = 3;
    ImGui::GetIO().DisplaySize = V(1610, 810);
    offsetX[1] = 17; offsetY[2] = 23;
    panels[1].x = 91; widgets[2].x = 42;
    require(saveConfiguration(), "configuration save succeeds");
    float savedX = quick.quickX, savedY = quick.quickY;
    quick.on = false; quick.items.back().v = 0; quick.quickX = quick.quickY = -1;
    offsetX[1] = offsetY[2] = 0; panels[1].x = widgets[2].x = 0;
    loadConfiguration();
    require(quick.on && quick.items.back().v == 1 && abs(quick.quickX - savedX) < .001f && abs(quick.quickY - savedY) < .001f,
            "configuration restores feature state, shortcut flag and position");
    require(offsetX[1] == 17 && offsetY[2] == 23 && panels[1].x == 91 && widgets[2].x == 42,
            "configuration restores menu and HUD positions");
    quick.on = false;
    require(saveConfiguration(), "configuration can atomically replace previous save");
    quick.on = true; loadConfiguration();
    require(!quick.on, "latest disabled state is restored too");
    Setting* captureSetting = nullptr;
    for (auto& setting : gui->items) if (setting.name == "Exclude From Capture") captureSetting = &setting;
    require(captureSetting && !captureExcluded(), "capture exclusion is available and opt-in");
    captureSetting->v = 1;
    require(captureExcluded(), "capture flag follows the UI setting");
    setMenuVisible(false);
    frame(40);
    require(captureExcluded() && ImGui::GetDrawData()->TotalVtxCount > 500,
            "capture preference does not disable HUD or rendering");
    require(saveConfiguration(), "capture preference saves");
    captureSetting->v = 0; loadConfiguration();
    require(captureExcluded(), "capture preference restores on restart");
    captureSetting->v = 0; saveConfiguration();
    captureSetting->v = 1; loadConfiguration();
    require(!captureExcluded(), "disabled capture preference restores too");
    gui->items[1].v = 2;
    saveConfiguration();
    coldUiStart = true;
    start = -1;
    frame(2);
    require(style() == 0 && chinese, "cold startup selects Opai while preserving chosen language");
    filesystem::remove(root / "configuration-v1.txt");
    filesystem::remove(root / "configuration-v1.tmp");
    filesystem::remove(root / "layout0.ini");
    ImGui::DestroyContext();
    filesystem::remove(root / "language.ini");
    filesystem::remove(root / "layout1.ini");
    filesystem::remove(root);
}
















