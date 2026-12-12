#pragma once
int style() {
    return int(gui->items[1].v);
}
bool glass() {
    return gui->items[2].v == 0;
}
S query;
bool focusSearch = false;


int preset = 1;
Row* popup = nullptr;
Setting* listOpen = nullptr;
bool configs = false;
float fourth(float t) {
    return 1 - powf(1 - clamp(t, 0.f, 1.f), 4);
}
struct Tween {
    float prev = 0, to = 0, t = 0, current = 0;
    float run(float target, float len = .3f) {
        if (target != to) {
            prev = current;
            to = target;
            t = T;
        }
        return current = prev + (to - prev) * fourth((T - t) / len);
    }
};
map<void*, Tween> animated;
void resetWindows();
void switchTo(int i) {

    resetWindows();
    gui->items[1].v = i;
    popup = nullptr;
    configs = false;
    listOpen = nullptr;
    query.clear();
    focusSearch = false;
    edit = false;
    change(true);
}
void setMenuVisible(bool show) {

    focusSearch = false;
    edit = false;
    popup = nullptr;
    listOpen = nullptr;
    configs = false;

    resetWindows();
    if (start >= 0) change(show);
    else menu = show; // Preserve first-frame layout / persisted settings initialization.
}
void outline(float x, float y, float w, float h, C c, float r, float a = 1) {
    dl->AddRect(pt(x, y), pt(x + w, y + h), color(c, a), r * z, max(1.f, z * .65f));
}
void shadow(float x, float y, float w, float h, float r) {
    for (int k = 1; k <= 11; k++)
        outline(x - k, y - k * .65f, w + 2 * k, h + 2 * k, 0, r + k, .14f * (1 - k / 12.f));
}
#include "IconPaths.hpp"
S lower(S s) {
    for (char& c : s)
        c = char(tolower((unsigned char)c));
    return s;
}
bool match(Row& r) {
    if (query.empty() || localeKey(r.name).find(localeKey(query)) != S::npos)
        return true;
    auto it = translations.find(localeKey(r.name));
    return it != translations.end() && it->second.find(query) != S::npos;
}
void languageButton(float x, float y, float w, float h, float size, C bg, C tint) {
    bool hover = menu && hit(x, y, w, h);
    static float u = 0;
    ease(u, hover, 18);
    rect(x, y, w, h, blend(bg, tint, .08f + .12f * u), h * .28f);
    outline(x, y, w, h, tint, h * .28f, .4f + .45f * u);
    float X = x + h * .64f, Y = y + h * .5f, R = h * .26f;
    dl->AddCircle(pt(X, Y), R * z, color(tint), 24, .8f * z);
    dl->AddEllipse(pt(X, Y), V(R * .46f * z, R * z), color(tint), 0, 24, .65f * z);
    line(X - R, Y, X + R, Y, tint, .65f);
    S caption = chinese ? "English" : "中文";
    label(x + (w + h) * .5f, Y, caption, size, tint, 1, .5f);
    if (hover && click()) {
        chinese = !chinese;
        if (!saveLanguage(root / "language.ini", chinese))
            message(chinese ? "无法保存语言偏好" : "Unable to save language");
    }
}
void search(float x, float y, float w, float h, bool nl, C text) {
    auto& io = ImGui::GetIO();
    if (click())
        focusSearch = hit(x, y, w, h) && menu;
    if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F))
        focusSearch = true;
    if (focusSearch) {
        if (ImGui::IsKeyPressed(ImGuiKey_Backspace) && query.size()) {
            size_t pos = query.size() - 1;
            while (pos && (query[pos] & 0xc0) == 0x80)
                --pos;
            query.resize(pos);
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Enter))
            focusSearch = false;
        for (auto c : io.InputQueueCharacters)
            if (c >= 32 && c != 127 && query.size() < 96) {
                if (c < 128)
                    query += char(c);
                else if (c < 2048) {
                    query += char(192 | (c >> 6));
                    query += char(128 | (c & 63));
                } else {
                    query += char(224 | (c >> 12));
                    query += char(128 | ((c >> 6) & 63));
                    query += char(128 | (c & 63));
                }
            }
    }
    rect(x, y, w, h, nl ? 0xe1011 : 0xffffff, 3, nl ? 1 : glass() ? .32 : .15);
    if (nl || focusSearch)
        outline(x, y, w, h, focusSearch ? 0x4584d0 : 0x202325, 2);
    if (nl)
        iconNeverlose(8, x + 14, y + h / 2, 11, focusSearch ? 0x3a85e2 : 0x677077);
    else
        iconMagnifier(0, x + 3, y + 3, 8, glass() ? 0x3f4b66 : 0xffffff);
    clip(x + h, y, w - h - 2, h);
    S s = query.empty() && !focusSearch ? (nl ? "Press CTRL+F to search within GUI" : "Search") : query;
    if (focusSearch && int(T * 2) % 2 == 0)
        s += "|";
    if (query.empty())
        label(x + h, y + h / 2, s, nl ? 12 : 6.5, text, .55f);
    else {
        float fs = (nl ? 12 : 6.5) * z;
        auto f = textFace(s);
        float tw = f->CalcTextSizeA(fs, 9999, 0, s.c_str()).x;
        dl->AddText(f, fs, pt(x + h - max(0.f, tw / z - (w - h - 4)), y + h / 2 - fs / (2 * z)),
                    color(text), s.c_str());
    }
    pop();
}
void moveWin(int id, float& x, float& y, float w, float h) {
    if (hit(x, y, w, id == 1 ? 12 : 17) && click()) {
        drag = 30 + id;
        dx = mx - x;
        dy = my - y;
    }
    if (drag == 30 + id) {
        float X = clamp(mx - dx, 4.f, max(4.f, W - w - 4)), Y = clamp(my - dy, 4.f, max(4.f, H - h - 4));
        offsetX[id] += X - x;
        offsetY[id] += Y - y;
        x = X;
        y = Y;
    }
}
void presetList(float x, float y, float, float step, C text, C) {
    label(x + 8, y + step / 2, "Auto Save", step * .35f, text);
}
#include "ModernWindows.hpp"
void resetWindows() {
    windows.clear();
    dragged = -1;
}
#include "Modern.hpp"
#include "Neverlose.hpp"




