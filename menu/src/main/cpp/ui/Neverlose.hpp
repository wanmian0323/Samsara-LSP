#pragma once
int nav = 0;
float nscroll = 0, ndest = 0, page = 1;
void neverlose() {
    float oldW = W, oldH = H, oldScale = scale;
    scale = min({1.f, (W - 16) / 760, (H - 16) / 620}) * scale;
    W = oldW * oldScale / scale;
    H = oldH * oldScale / scale;
    cx = W / 2;
    cy = H / 2;
    transform(zoom);
    float x = clamp(cx - 380 + offsetX[2], 4.f, W - 764), y = clamp(cy - 310 + offsetY[2], 4.f, H - 624);
    moveWin(2, x, y, 760, 620);
    C text = 0xbdc3c7, white = 0xedf3f5, ac = 0x3a85e2;
    shadow(x, y, 760, 620, 4);
    frost(x, y, 184, 620, 4);
    rect(x, y, 184, 620, 0xa0b0b, 4, .82);
    rect(x + 180, y, 580, 620, 0x080808, 4);
    line(x + 180, y, x + 180, y + 620, 0x242525);
    line(x + 180, y + 64, x + 760, y + 64, 0x1c1d1d);
    font = rockB;
    for (int i = 0; i < 9; i++) {
        S s = "NEVERLOSE";
        float X = x + 18 + width(s.substr(0, i), 24) + .9f * i;
        label(X + .5, y + 35.5, s.substr(i, 1), 24, 0x5cbadd, 34.f / 255);
        label(X, y + 35, s.substr(i, 1), 24, 0xf1fafd);
    }
    font = rockM;
    const char* names[] = {"Combat",  "Targets", "Movement",   "Player",
                           "Visuals", "Misc",    "HUD Editor", "Configs"};
    const char* groups[] = {"Combat", "Player", "Visuals", "Miscellaneous"};
    int ys[] = {96, 132, 200, 236, 304, 372, 408, 444}, gy[] = {79, 183, 287, 355},
        ids[] = {0, 7, 1, 2, 3, 4, 6, 5};
    for (int i = 0; i < 4; i++)
        label(x + 20, y + gy[i], groups[i], 10.5, 0x646b6d);
    static float bar = 96;
    rect(x + 10, y + ease(bar, ys[nav]), 160, 29, 0x3d3d3b, 3);
    taken = !menu || listOpen;
    languageButton(x + 16, y + 511, 148, 31, 13, 0x11191f, 0x81bcff);
    for (int j = 0; j < 8; j++) {
        float Y = y + ys[j];
        bool hv = hit(x + 10, Y, 160, 29);
        if (hv && click()) {
            if (j == 6) {
                change(false);
                edit = true;
            } else {
                nav = j;
                nscroll = ndest = page = 0;
                query.clear();
            }
        }
        if (hv && j != nav)
            rect(x + 10, Y, 160, 29, 0xffffff, 3, .06);
        iconNeverlose(j, x + 28, Y + 14.5, 14, ac);
        label(x + 47, Y + 14.5, names[j], 12.5, j == nav ? white : text);
    }
    line(x, y + 558, x + 180, y + 558, 0x30322f);
    dot(x + 30, y + 589, 16, 0x20323f);
    label(x + 30, y + 589, "P", 15, white, 1, .5);
    label(x + 57, y + 581, "Player", 12, white);
    label(x + 57, y + 597, "Samsara B1", 10.5, ac);
    font = rock;
    S before = query;
    search(x + 202, y + 19, 330, 27, true, text);
    if (before != query) {
        ndest = nscroll = page = 0;
        if (nav == 7)
            nav = 0;
    }
    label(x + 644, y + 32, "Auto Save", 12, text, 1, .5f);
    alpha *= ease(page, 1);
    static map<Row*, bool> folded;
    static map<Row*, float> amount;
    static float Xlist, Ylist, ls = 0;
    static int openedFrame = -1;
    static Setting* shown = nullptr;
    static float reveal = 0;
    float ends[2] = {};
    float avail[2] = {};
    clip(x + 202, y + 84, 536, 516);
    if (hit(x + 202, y + 84, 536, 516))
        ndest -= ImGui::GetIO().MouseWheel * 48;
    ease(nscroll, ndest, 28);
    if (nav == 7) {
        label(x + 202, y + 100, "Saved configurations", 13, white);
        presetList(x + 202, y + 124, 536, 34, text, ac);
    }
    auto drawSection = [&](Row& r, bool global) {
        int k = avail[0] <= avail[1] ? 0 : 1;
        float X = x + 202 + k * 280, Y = y + 84 + ends[k] - nscroll;
        int count = int(r.items.size()) + !global;
        avail[k] += 46 + 29 * count;
        float& v = amount.try_emplace(&r, 1.f).first->second;
        ease(v, !folded[&r]);
        ends[k] += 46 + 29 * count * v;
        if (hit(X, Y, 256, 25) && (click() || click(1))) {
            if (mx > X + 179 && mx < X + 237 && !global)
                binding = &r;
            else
                folded[&r] = !folded[&r];
        }
        font = rockM;
        label(X + 8, Y + 10, r.name, 13, white);
        font = rock;
        rect(X + 180, Y + 2, 55, 17, 0x101314, 2);
        label(X + 185, Y + 10,
              global          ? "GLOBAL"
              : binding == &r ? "..."
              : r.key         ? ImGui::GetKeyName(ImGuiKey(r.key))
                              : "NONE",
              9, 0x77858e);
        float ang = (v - 1) * PI / 2;
        for (int q : {-1, 1})
            line(X + 249 + q * 3 * cosf(ang) + 1.5 * sinf(ang),
                 Y + 12 + q * 3 * sinf(ang) - 1.5 * cosf(ang), X + 249 - 1.5 * sinf(ang),
                 Y + 12 + 1.5 * cosf(ang), 0x65717a, 1.4);
        line(X + 6, Y + 24, X + 256, Y + 24, 0x222425);
        Y += 28;
        clip(X, Y, 256, 29 * count * v);
        float a = alpha;
        alpha *= v;
        for (int i = global ? 0 : -1; i < int(r.items.size()); i++, Y += 29) {
            Setting* s = i < 0 ? nullptr : &r.items[i];
            float B = Y + 14.5f;
            bool hv = hit(X, Y, 256, 29);
            float& feedback = s ? s->pulse : r.hover;
            rect(X, Y + 1, 256, 27, 0x244568, 2, .34 * ease(feedback, hv, 24));
            clip(X, Y, s && s->type ? 126 : 220, 29);
            label(X + 8, B, s ? s->name : "Enabled", 11.5, text);
            pop();
            if (!s || !s->type) {
                if (hv && click()) {
                    if (s)
                        s->v = !s->v;
                    else
                        toggle(r);
                }
                float t = s ? ease(s->a, s->v, 45) : r.active;
                rect(X + 227, B - 6, 28, 12, blend(0x111518, 0xb2537, t), 6);
                dot(X + 233 + t * 16, B, 8.5, ac, .094 * t);
                dot(X + 233 + t * 16, B, 5.5, blend(0x586168, ac, t));
            } else if (s->type == 1) {
                if (hit(X + 130, Y, 96, 29) && click())
                    moving = s;
                if (moving == s)
                    s->v =
                        clamp(s->l + s->d * roundf((mx - X - 130) / 88 * (s->h - s->l) / s->d), s->l, s->h);
                float t = ease(s->a, (s->v - s->l) / (s->h - s->l), 40);
                rect(X + 130, B - 1, 88, 2, 0x24292e, 1);
                rect(X + 130, B - 1, t * 88, 2, ac, 1);
                dot(X + 130 + t * 88, B, 4, ac);
                char value[20];
                snprintf(value, sizeof value, "%.4g", s->v);
                label(X + 254, B, value, 11, text, 1, 1);
            } else {
                rect(X + 130, B - 10, 126, 20, 0xb0c0d, 2);
                outline(X + 130, B - 10, 126, 20, hv ? 0x2b4b65 : 0x1e2225, 2);
                clip(X + 134, Y, 102, 29);
                label(X + 137, B, s->options[int(s->v)], 11.5, text);
                pop();
                label(X + 243, B, "v", 10, text);
                if (hv && click()) {
                    openedFrame = ImGui::GetFrameCount();
                    shown = listOpen = s;
                    ls = 0;
                    Xlist = X + 130;
                    Ylist = B + 11;
                    if (Ylist + min(175.f, 25.f * s->options.size()) > H)
                        Ylist = B - 11 - min(175.f, 25.f * s->options.size());
                }
            }
        }
        alpha = a;
        pop();
    };
    if (nav == 1 && query.empty()) {
        drawSection(targets[0], true);
        drawSection(targets[1], true);
    } else if (nav != 7)
        for (int j = 0; j < 5; j++)
            if (!query.empty() || ids[nav] == j)
                for (auto& r : panels[j].rows)
                    if (match(r))
                        drawSection(r, false);
    if (!ends[0] && nav != 7)
        label(x + 214, y + 110, "No modules found", 13, text);
    pop();
    ndest = clamp(ndest, 0.f, max(0.f, max(ends[0], ends[1]) - 534));
    alpha = opacity;
    taken = !menu;
    if (shown && ease(reveal, listOpen != nullptr, 36) > .001f) {
        float h = min(175.f, 25.f * shown->options.size()) * reveal;
        bool hv = hit(Xlist, Ylist, 126, h);
        if (!hv && click() && openedFrame != ImGui::GetFrameCount())
            listOpen = nullptr;
        if (hv)
            ls = clamp(ls - ImGui::GetIO().MouseWheel * 25, 0.f,
                       max(0.f, 25.f * shown->options.size() - 175));
        rect(Xlist, Ylist, 126, h, 0x13181c, 3);
        clip(Xlist, Ylist, 126, h);
        for (int j = 0; j < int(shown->options.size()); j++) {
            float Y = Ylist + j * 25 - ls;
            bool over = hit(Xlist, Y, 126, 25);
            if (over)
                rect(Xlist, Y, 126, 25, 0x1d3248);
            label(Xlist + 7, Y + 12, shown->options[j], 11.5, shown->v == j ? ac : text);
            if (over && click() && openedFrame != ImGui::GetFrameCount()) {
                shown->v = j;
                listOpen = nullptr;
            }
        }
        pop();
    }
    W = oldW;
    H = oldH;
    scale = oldScale;
    cx = W / 2;
    cy = H * .112f + 170.8f;
    transform(1);
}

