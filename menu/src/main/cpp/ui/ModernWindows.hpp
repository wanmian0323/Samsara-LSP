#pragma once
struct WindowState {
    Row* r;
    float x, y, h = 0, dest = 0, scroll = 0;
    bool visible = true;
    Tween tween, enabled;
    map<Setting*, Tween> checks;
    float height() {
        float total = 47;
        if (r)
            for (auto& s : r->items)
                total += s.type == 1 ? 26 : 18;
        return r ? total : 95;
    }
};
vector<WindowState> windows;
int dragged = -1;
void openWindow(Row* row, float x, float y) {
    for (auto& w : windows)
        if (w.r == row)
            return;
    float X = x + 510, Y = y;
    if (windows.size()) {
        auto& last = windows.back();
        if (last.y + last.h < y + 343) {
            Y = last.y + last.h + 10;
            X = last.x;
        } else
            X = last.x + 162;
        if (windows.size() > 4 || X + 152 > W - 4) {
            X = windows[0].x;
            Y = windows[0].y;
            windows[0].visible = false;
        }
    }
    if (X + 152 > W - 4)
        X = max(4.f, x - 162);
    Y = clamp(Y, 4.f, H - 200);
    WindowState w{row, X, Y};
    w.h = min(200.f, w.height());
    w.tween.run(1);
    windows.push_back(w);
}
int activeWindow() {
    for (int i = int(windows.size()) - 1; i >= 0; i--) {
        auto& w = windows[i];
        if (w.visible && hit(w.x, w.y, 152, w.h))
            return i;
    }
    return -1;
}
void drawWindows(bool g, C text, C ac) {
    if (!ImGui::IsMouseDown(0))
        dragged = -1;
    int front = dragged >= 0 ? dragged : activeWindow();
    if (front < 0 && click() && !hit(cx - 250 + offsetX[1], H / 2 - 171.5f + offsetY[1], 500, 343))
        for (auto& w : windows)
            w.visible = false;
    float originalX = cx, originalY = cy;
    for (int j = 0; j < int(windows.size()); j++) {
        auto& w = windows[j];
        auto* r = w.r;
        if (!menu)
            w.visible = false;
        float a = w.tween.run(w.visible);
        if (a < .001f)
            continue;
        alpha = a;
        taken = !menu || front != j || !w.visible;
        float x = w.x, y = w.y, h = w.h;
        cx = x + 76;
        cy = y + h / 2;
        transform(.5 + .5 * a);
        if (hit(x + 135, y + 9, 8, 8) && click())
            w.visible = false;
        else if (hit(x, y, 152, 24) && click()) {
            dragged = j;
            dx = mx - x;
            dy = my - y;
        }
        if (dragged == j) {
            w.x = clamp(ImGui::GetMousePos().x / scale - dx, 4.f, W - 156);
            w.y = clamp(ImGui::GetMousePos().y / scale - dy, 4.f, H - h - 4);
        }
        if (g)
            glassPanel(x, y, 152, h, 6 + 5 * a, a);
        else {
            for (int k = 3; k >= 1; k--)
                rect(x - k * 2, y - k * 2, 152 + k * 4, h + k * 4, 0, 8 + k * 2, 22.f / 255);
            rect(x, y, 152, h, 0x1b1c23, 6 + 5 * a, 247.f / 255);
        }
        baseText(x + 9, y + 16, r ? r->raw : "Configs", 9, text);
        iconClose(0, x + 135, y + 9, 8, hit(x + 135, y + 9, 8, 8) ? text : g ? 0x3f4b66 : 0xffffff);
        auto sep = [&](float Y) {
            rect(x, Y, 152, .5, g ? 0x2d3b55 : 0xffffff, 0, (g ? 48.f : 10.f) / 255);
        };
        sep(y + 23.5);
        clip(x, y + 24, 152, h - 29);
        if (!r)
            presetList(x, y + 24, 152, 22, text, ac);
        else {
            if (hit(x, y + 24, 152, h - 29))
                w.dest = clamp(w.dest - ImGui::GetIO().MouseWheel * 18, 0.f, w.height() - h);
            float Y = y + 24 - ease(w.scroll, w.dest, 14);
            if (hit(x, Y, 152, 18) && click())
                toggle(*r);
            float t = w.enabled.run(r->on);
            baseText(x + 10, Y + 12, "Enabled", 8, text, .7 + .3 * t);
            modernToggle(x + 130, Y + 5, t, false);
            Y += 18;
            sep(Y);
            for (auto& s : r->items) {
                bool hv = hit(x, Y, 152, s.type == 1 ? 26 : 18);
                if (s.type == 0) {
                    if (hv && click())
                        s.v = !s.v;
                    float u = w.checks[&s].run(s.v);
                    baseText(x + 10, Y + 12, s.name, 8, text, .7 + .3 * u);
                    modernToggle(x + 130, Y + 5, u, false);
                } else {
                    baseText(x + 10, Y + 12, s.name, 8, g ? 0x3f4b66 : text, g ? 168.f / 255 : 179.f / 255);
                    if (s.type == 2) {
                        if (hv && click())
                            s.v = (int(s.v) + 1) % s.options.size();
                        baseText(x + 142, Y + 11.5, s.options.at(int(s.v)), 7, ac, 1, 1);
                    } else {
                        if (hv && click())
                            moving = &s;
                        if (moving == &s)
                            s.v = clamp(s.l + s.d * roundf((mx - x - 10) / 132 * (s.h - s.l) / s.d), s.l,
                                        s.h);
                        char buf[32];
                        snprintf(buf, sizeof buf, "%.2f", s.v);
                        S val = buf;
                        while (val.back() == '0') {
                            val.pop_back();
                        }
                        if (val.back() == '.')
                            val.pop_back();
                        baseText(x + 142, Y + 11.5, val, 7, g ? 0x3f4b66 : text,
                                 g ? 168.f / 255 : 179.f / 255, 1);
                        float fill = 132 * clamp((s.v - s.l) / (s.h - s.l), 0.f, 1.f);
                        rect(x + 10, Y + 20, 132, 2, g ? 0x33425e : 0xffffff, 1, (g ? 58.f : 46.f) / 255);
                        rect(x + 10, Y + 20, fill, 2, ac, 1);
                        rect(x + 8.5 + fill, Y + 17, 3, 8, 0xffffff, 1.5);
                    }
                }
                Y += s.type == 1 ? 26 : 18;
                sep(Y);
            }
        }
        pop();
    }
    if (dragged < 0)
        windows.erase(remove_if(windows.begin(), windows.end(),
                                [](auto& w) { return !w.visible && w.tween.current < .001f; }),
                      windows.end());
    popup = nullptr;
    configs = false;
    for (auto& w : windows)
        if (w.visible) {
            if (w.r)
                popup = w.r;
            else
                configs = true;
        }
    cx = originalX;
    cy = originalY;
    transform(zoom);
    alpha = opacity;
    taken = !menu;
}
