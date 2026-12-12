#pragma once
#include <sstream>
#include <iomanip>
using namespace std;
using S = string;
using C = unsigned;
filesystem::path root;
#include "Localization.hpp"
#include "Model.hpp"
#include "Preferences.hpp"
#include "Catalog.hpp"
#include "Canvas.hpp"
#ifndef SAMSARA_HEADLESS
#include "../graphics/Backdrop.hpp"

#include "../graphics/Assets.hpp"
#endif
#include "../graphics/DemoScene.hpp"
#include "HudEffects.hpp"
#include "HudWidgets.hpp"
#include "HudEditor.hpp"
#include "Opai.hpp"
void change(bool show) {
    menu = show;
    start = uiNow();
    closeA = opacity;
    closeZ = zoom;
    config = false;
    binding = nullptr;
    drag = -1;
    moving = nullptr;
}

#include "MenuControls.hpp"
#include "QuickSwitches.hpp"

// Each renderer has one active ImGui context on the GLSurfaceView thread.
void render() {
    auto& io = ImGui::GetIO();
    dl = ImGui::GetBackgroundDrawList();
    dt = min(io.DeltaTime, .08f);
    T = uiNow();
    float fitScale = min(io.DisplaySize.x / 852, io.DisplaySize.y / 432);
    float requestedScale = 1;
    if (gui) for (const auto& setting : gui->items)
        if (setting.name == "UI Scale") requestedScale = setting.v;
    scale = min(fitScale, min(fitScale, screenDensity * 1.15f) * requestedScale);
    W = io.DisplaySize.x / scale;
    H = io.DisplaySize.y / scale;
    cx = W / 2;
    cy = H * .112f + 170.8f;
    if (start < 0) {
        start = uiNow();
        for (int i = 0; i < 5; i++) {
            panels[i].x = 30 + 160 * i;
            panels[i].y = H * .112f;
        }
        widgets[0] = {cx - 111, 21, 222, 23};
        widgets[1] = {W - 145, H * .35f, 136, 90};
        widgets[2] = {9, H * .61f, 78, 68};
        widgets[3] = {9, H - 89, 182, 80};
        widgets[4] = {cx - 61, H - 112, 122, 40};
        widgets[5] = {W - 167, H - 98, 150, 49};
        persist(0, false);
        loadConfiguration();
        if (coldUiStart) { gui->items[1].v = 0; coldUiStart = false; }
        for (auto& p : panels)
            for (auto& r : p.rows) {
                S out;
                for (int j = 0; j < int(r.name.size()); j++) {
                    if (j && isupper((unsigned char)r.name[j]) &&
                        (islower((unsigned char)r.name[j - 1]) || islower((unsigned char)r.name[j + 1])))
                        out += ' ';
                    out += r.name[j];
                }
                r.raw = r.name;
                r.name = out;
            }
    }
    for (const auto& setting : gui->items)
        if (setting.name == "Language") chinese = setting.v != 0;
    if (!ImGui::IsMouseDown(0)) {
        drag = -1;
        moving = nullptr;
    }
    auto press = [](int k) { return ImGui::IsKeyPressed(ImGuiKey(k), false); };
    if (!binding && !focusSearch) {
        if (press(ImGuiKey_F4))
            message("Breaking Stone", 2);
        if (press(ImGuiKey_F5))
            message("Scaffold Toggled", 1);
        if (press(ImGuiKey_F6))
            hud->items[8].v = !hud->items[8].v;
        if (press(ImGuiKey_F7))
            hud->items[6].v = !hud->items[6].v;
        if (press(ImGuiKey_F8))
            gui->items[2].v = !gui->items[2].v;
    }
    if (!binding)
        for (int i = 0; i < 3; i++)
            if (press(ImGuiKey_F1 + i))
                switchTo(i);
    if (binding) {
        for (int k = ImGuiKey_NamedKey_BEGIN; k <= ImGuiKey_F12; k++)
            if (press(k)) {
                binding->key = k == ImGuiKey_Escape ? 0 : k;
                binding = nullptr;
                break;
            }
    } else if (press(ImGuiKey_RightShift) || press(ImGuiKey_Escape)) {
        if (listOpen)
            listOpen = nullptr;
        else if (focusSearch) {
            focusSearch = false;
            query.clear();
        } else if (popup || configs) {
            for (auto& w : windows)
                w.visible = false;
            popup = nullptr;
            configs = false;
        } else if (edit) {
            edit = false;
            change(true);
        } else if (menu || press(ImGuiKey_RightShift))
            change(!menu);
    } else if (!menu && !edit) {
        for (auto& p : panels)
            for (auto& r : p.rows)
                if (r.key && press(r.key))
                    toggle(r);
    }
    for (auto& p : panels) {
        p.x = clamp(p.x, 1.f, W - 153);
        p.y = clamp(p.y, 1.f, H - 50);
        for (auto& r : p.rows)
            ease(r.active, r.on, 30);
    }
    bool pink = gui->items[0].v;
    accent = pink ? 0xffb4aa : 0xbbc3ff;
    enabled = pink ? 0xdf9d95 : 0xa8b0e7;
    ink = pink ? 0x5f150f : 0x172778;
    head = pink ? 0x161110 : 0x1c1f29;
    body = pink ? 0x1a1413 : 0x151315;
    field = pink ? 0x2e2625 : 0x2d2d38;
    fg = pink ? 0xede0de : 0xe4e1e6;
    static int prevStyle = -1;
    if (prevStyle != style()) {
        if (prevStyle >= 0)
            switchTo(style());
        prevStyle = style();
        save(0);
    }
    float t = max(0.f, T - start);
    opacity = menu ? 1 - expf(-30 * t) : closeA * expf(-30 * t);
    zoom = menu ? (t >= .32f ? 1 : 1 + .18f * expf(-17 * t) * cosf(23 * t))
                : closeZ + .6f * (1 - expf(-30 * t));
    if (style() == 1) {
        float u = fourth(t / .4f);
        opacity = menu ? u : closeA * (1 - u);
        zoom = .5f + .5f * opacity;
    }
    if (style() == 2) {
        opacity = menu ? 1 - expf(-22 * t) : closeA * expf(-22 * t);
        zoom = .975f + .025f * opacity;
    }
    transform(1);
    alpha = 1;
    taken = false;
    font = google;
    if (demoScene) {
        scene();
        snapshotScene();
    }
    drawHUD();
    drawQuickSwitches();
    font = google;
    if (opacity < .01f)
        return;
    alpha = opacity;
    if (style() != 2) {
        if (demoScene) {
            snapshotScene();
            frost(0, 0, W, H, 0, 1);
        }
        rect(0, 0, W, H, 0x111224, 0, .24);
    }
    if (style() == 1) {
        cy = H / 2;
        transform(zoom);
        font = product;
        modern();
        font = google;
    } else if (style() == 2) {
        font = rock;
        neverlose();
        font = google;
    } else {
        transform(zoom);
        float X = W - 182;
        ease(configA, config, 30);
        font = regular;
        float cw = width("Configurations", 7.25f) + 3.75f, chipX = W + 1.125f - cw,
              chipY = max(4.f, H * .112f - 2) + .125f;
        font = google;
        bool chipHit = hit(chipX, chipY, cw, 11.75f);
        taken = !menu || (!config && chipHit) ||
                (config && mx >= X && mx < X + 152 && my >= 8 && my < 29 + configA * 66);
        bool blocked = taken;
        int top = -1;
        for (int i = 4; i >= 0; i--) {
            auto& p = panels[i];
            float h = 7;
            for (auto& r : p.rows)
                h += 19.6f + r.height * r.expand;
            if (hit(p.x, p.y, 152, 21 + min({h, 320.6f, H - p.y - 29}) * p.fold)) {
                top = i;
                break;
            }
        }
        for (int i = 0; i < 5; i++)
            if (drag != i) {
                taken = blocked || top != i || drag >= 0;
                column(i);
            }
        taken = !menu;
        if (drag >= 0 && drag < 5)
            column(drag);
        taken = !menu;
        if (!config) {
            font = regular;
            rect(chipX, chipY, cw, 11.75, 0x131316, 3.875);
            label(chipX + 2, chipY + 5.875, "Configurations", 7.25, fg);
            font = google;
            if (menu && chipHit && (click() || click(1)))
                config = true;
        } else {
            rect(X, 8, 152, 21, head, 7);
            label(X + 10, 18.5, "Configurations", 9.2);
            label(X + 141, 18.5, config ? "-" : "+", 11, accent, 1, 1);
            if (hit(X, 8, 152, 21) && (click() || click(1)))
                config = false;
        }
        if (configA > .001f) {
            clip(X, 29, 152, 66 * configA);
            rect(X, 29, 152, 66, body, 5, .98);
            label(X + 10, 44, "Auto Save", 9, accent);
            pop();
        }
    }
    transform(1);
    alpha = opacity;
    taken = !menu;
    float x = W - 34.7f, y = H - 34.7f + 34.7f * (menu ? expf(-30 * t) : 1 - opacity);
    bool hv = hit(x, y, 26.7, 26.7);
    pencil(x, y);
    if (hv && (click(1) || click())) {
        edit = true;
        change(false);
    }

}








