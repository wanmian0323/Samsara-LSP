#pragma once
struct Setting {
    S name;
    int type;
    float v, l = 0, h = 1, d = 1;
    vector<S> options;
    bool open = false;
    float a = 0, drop = 0, pulse = 0;
};
Setting num(S n, float v, float l, float h, float d) {
    return {n, 1, v, l, h, d};
}
Setting flag(S n, bool b) {
    return {n, 0, float(b)};
}
Setting mode(S n, vector<S> a) {
    return {n, 2, 0, 0, float(a.size() - 1), 1, a};
}
struct Row {
    S name;
    bool on;
    vector<Setting> items;
    bool open = false;
    float active = 0, hover = 0, expand = 0, ripple = 0, rx = 0, ry = 0, height = 0;
    int key = 0;
    S raw, id;
    float quickX = -1, quickY = -1;
};
struct Panel {
    S name;
    vector<Row> rows;
    float x = 0, y = 0, scroll = 0, dest = 0, fold = 1;
    bool open = true;
} panels[5] = {{"Combat"}, {"Movement"}, {"Player"}, {"Visual"}, {"Misc"}};
struct Box {
    float x, y, w, h;
};
Box widgets[6];
Row targets[2] = {{"Combat", true, {}}, {"Visual", true, {}}};
Row *hud, *gui, *binding;
Setting* moving;

bool coldUiStart = true;
bool menu = true, edit = false, config = false, taken = false;
float dt, T, start = -1, opacity = 0, zoom = 1, closeA, closeZ, W, H, scale, z, alpha = 1, mx, my, cx, cy,
             dx, dy, configA;
// Keep UI timers monotonic when Android recreates the EGL / ImGui context.
float screenDensity = 3;
float offsetX[3]{}, offsetY[3]{};
float uiClockOffset = 0;
float uiNow() { return uiClockOffset + float(ImGui::GetTime()); }
void resetUiContextClock() {
    uiClockOffset = T;
    T = uiNow();
    start = -1;
    opacity = closeA = 0;
    zoom = closeZ = 1;
    z = scale = 1;
    menu = true;
    edit = false;
}
int drag = -1;
C accent, enabled, ink, head, body, field, fg;
ImDrawList* dl;
struct Notice {
    S text;
    float born, life;
    int kind;
};
vector<Notice> notices;
void message(S s, int kind = 0) {
    if (kind || (!notices.empty() && notices.back().kind))
        notices.clear();
    notices.push_back({s, T, kind ? 2.5f : .8f, kind});
    if (notices.size() > 3)
        notices.erase(notices.begin());
}
void add(int i, S n, bool b, vector<Setting> a) {
    panels[i].rows.push_back({n, b, a});
}






