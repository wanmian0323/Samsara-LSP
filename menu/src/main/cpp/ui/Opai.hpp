#pragma once
float settingHeight(Setting& s) {
    return s.type == 2 ? 40 + 20 * s.options.size() * s.drop : s.type ? 20 : 19.6f;
}
void control(Setting& s, float x, float y) {
    bool over = hit(x, y, 152, settingHeight(s));
    label(x + 10, y + (s.type == 0 ? 10 : 7), s.name, 8.3f, fg);
    if (s.type == 0) {
        if (over && click())
            s.v = !s.v;
        float t = ease(s.a, s.v), stretch = 4 * t * (1 - t) * 3;
        rect(x + 116, y + 2, 26, 16, blend(0x938f99, accent, t), 8);
        rect(x + 117, y + 3, 24, 14, field, 7, 1 - t);
        float X = x + 118 + (10 - stretch) * t;
        rect(X, y + 4, 12 + stretch, 12, blend(0xc4c0cc, ink, t), 6);
        line(X + 3, y + 10, X + 5, y + 12, accent, 1, t);
        line(X + 5, y + 12, X + 9, y + 8, accent, 1, t);
    } else if (s.type == 1) {
        if (over && click())
            moving = &s;
        if (moving == &s)
            s.v = clamp(s.l + s.d * roundf((mx - x - 10) / 132 * (s.h - s.l) / s.d), s.l, s.h);
        float t = ease(s.a, (s.v - s.l) / (s.h - s.l), 35);
        char buf[32];
        snprintf(buf, sizeof buf, "%.4g", s.v);
        label(x + 142, y + 6.5, buf, 8.5, fg, 1, 1);
        rect(x + 10, y + 14.35, 132, 2.5, 0x484858, 1.25);
        rect(x + 10, y + 14.35, 132 * t, 2.5, accent, 1.25);
        dot(x + 10 + 132 * t, y + 15.6, 7, accent, .25 * ease(s.pulse, moving == &s || over));
        dot(x + 10 + 132 * t, y + 15.6, 4, accent);
    } else {
        if (hit(x + 10, y + 16, 132, 21) && click())
            s.open = !s.open;
        rect(x + 10, y + 16, 132, 21, field, 2);
        rect(x + 11, y + 36, 130, 1, 0xc4c0cc);
        label(x + 16, y + 26, s.options.at(int(s.v)));
        for (int j : {-1, 1})
            line(x + 133 + j * 3, y + 25 + 3 * s.drop, x + 133, y + 28 - 3 * s.drop, fg);
        clip(x + 10, y + 39, 132, 20 * s.options.size() * s.drop);
        for (int j = 0; j < int(s.options.size()); j++) {
            float Y = y + 39 + 20 * j;
            bool hv = hit(x + 10, Y, 132, 20);
            if (hv && click()) {
                s.v = j;
                s.open = false;
            }
            rect(x + 10, Y, 132, 20, s.v == j ? 0x414253 : hv ? 0x383845 : field);
            if (s.v == j)
                dot(x + 18, Y + 10, 2, accent);
            label(x + 25, Y + 10, s.options[j]);
        }
        pop();
    }
}
void toggle(Row& r) {
    r.on = !r.on;
    message(r.name + (r.on ? " enabled" : " disabled"));
}
void column(int i) {
    auto& p = panels[i];
    float total = 0;
    for (auto& r : p.rows) {
        r.height = 0;
        for (auto& s : r.items) {
            ease(s.drop, s.open, 40);
            r.height += settingHeight(s);
        }
        total += 19.6f + r.height * ease(r.expand, r.open, 40);
    }
    float h = min({total + 7, 320.6f, H - p.y - 29}) * ease(p.fold, p.open, 40);
    if ((hit(p.x, p.y, 152, 21) || drag == i) && !taken) {
        grab(i, p.x, p.y, 152, 21 + h);
        if (click(1))
            p.open = !p.open;
    }
    float x = p.x, y = p.y + 21;
    rect(x, p.y, 152, 21, head, 7, 1, h > .5f ? ImDrawFlags_RoundCornersTop : 0);
    label(x + 10, p.y + 10.5, p.name, 9.2, fg);
    if (h <= .5f)
        return;
    rect(x, y, 152, h, body, 7, .8, ImDrawFlags_RoundCornersBottom);
    float maxS = max(0.f, total + 7 - h);
    if (hit(x, y, 152, h))
        p.dest -= ImGui::GetIO().MouseWheel * 38;
    p.dest = clamp(p.dest, 0.f, maxS);
    float Y = y - ease(p.scroll, p.dest, 14);
    clip(x, y, 152, max(0.f, h - 7));
    for (auto& r : p.rows) {
        bool hv = hit(x, Y, 152, 19.6);
        if (hv && (click() || click(1) || click(2))) {
            r.rx = mx - x;
            r.ry = my - Y;
            r.ripple = 1;
            if (click())
                toggle(r);
            if (click(1) && !r.items.empty())
                r.open = !r.open;
            if (click(2))
                binding = &r;
        }
        float t = r.active, u = ease(r.hover, hv);
        rect(x, Y, 152, 19.6, fg, 0, .05f * u);
        rect(x, Y, 152, 19.6, blend(enabled, 0xffffff, .1f * u), 0, t);
        if (r.ripple > 0) {
            clip(x, Y, 152, 19.6);
            float radius = hypotf(max(r.rx, 152 - r.rx), max(r.ry, 19.6f - r.ry));
            float k = max(0.f, 1 - (1 - r.ripple) / .75f);
            dot(x + r.rx, Y + r.ry, max(.5f, radius * (1 - k * k * k)), fg, .22 * r.ripple * r.ripple);
            pop();
            r.ripple -= dt / .42f;
        }
        label(x + 10, Y + 9.8, binding == &r ? "Press a key" : r.name, 8.3, blend(fg, ink, t));
        Y += 19.6;
        if (r.expand > .001f) {
            clip(x, Y, 152, r.height * r.expand);
            float yy = Y;
            for (auto& s : r.items) {
                control(s, x, yy);
                yy += settingHeight(s);
            }
            pop();
            Y += r.height * r.expand;
        }
    }
    pop();
    if (maxS > 0 && h > 14) {
        float bar = max(9.f, (h - 7) * (h - 7) / total);
        rect(x + 148.5, y + (h - 7 - bar) * p.scroll / maxS, 2.5, bar, 0x636472, 1.25, .8);
    }
}
