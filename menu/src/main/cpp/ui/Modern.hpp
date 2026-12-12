#pragma once
void modern() {
    static float scroll = 0, dest = 0, anchors[5]{}, limit = 0;
    static Tween pill;
    bool g = glass();
    C text = g ? 0x2a344a : 0xffffff, ac = g ? 0x648fe8 : 0x9747ff;
    float x = clamp(cx - 250 + offsetX[1], 4.f, W - 504),
          y = clamp(H / 2 - 171.5f + offsetY[1], 4.f, H - 347);
    moveWin(1, x, y, 500, 343);
    if (g) {
        glassPanel(x, y, 500, 343, 16, 1);
        glassSidebar(x + 5, y + 5, 109, 333);
    } else {
        rect(x, y, 500, 343, 0xc0d12, 16, 242.f / 255);
        rect(x + 5, y + 5, 109, 333, 0x23252e, 12, 140.f / 255);
    }
    taken = !menu || activeWindow() >= 0 || dragged >= 0;
    languageButton(x + 13, y + 306, 93, 21, 8.5f, g ? 0xecf3ff : 0x23252e, g ? 0x264f94 : 0xdbc6ff);
    search(x + 13, y + 13, 93, 14, false, text);
    label(x + 14, y + 38, "Functions", 6, text, .52);
    int order[] = {0, 1, 3, 2, 4, 5};
    const char* names[] = {"Combat", "Movement", "Visuals", "Player", "Other", "Configs"};
    int chosen = 0;
    for (int j = 1; j < 5; j++)
        if (dest + .5 >= anchors[j] && anchors[j] >= 0)
            chosen = j;
    float pillY = y + 43 + pill.run(chosen * 18, .15);
    if (g) {
        gradient(x + 12, pillY, 95, 16, 5, 0x6e9ceb, .82, 0x648fe8, .7);
        strokeBox(x + 12, pillY, 95, 16, 5, 0xffffff, 82.f / 255, .7);
    } else
        rect(x + 12, pillY, 95, 16, ac, 5);
    for (int j = 0; j < 6; j++) {
        float Y = y + 43 + j * 18 + (j == 5 ? 6 : 0);
        bool hv = hit(x + 12, Y, 95, 17);
        if (hv && click()) {
            if (j == 5) {
                openWindow(nullptr, x, y);
            } else {
                query.clear();
                dest = max(0.f, anchors[j]);
            }
        }
        if (hv)
            rect(x + 12, Y, 95, 17, text, 4, .08);
        C col = j == chosen ? 0xffffff : text;
        if (j == 5)
            iconFolder(0, x + 18, Y + 4, 8, col);
        else
            iconCategory(order[j], x + 18, Y + 4, 8, col);
        baseText(x + 32, Y + 10.5, names[j], 7, col);
    }
    if (query.size() && focusSearch && ImGui::GetIO().InputQueueCharacters.Size)
        dest = 0;
    if (hit(x + 114, y, 386, 343))
        dest -= ImGui::GetIO().MouseWheel * 34;
    dest = clamp(dest, 0.f, limit);
    ease(scroll, dest, 14);
    clip(x + 116, y + 9, 382, 325);
    float off = 0;
    for (int j = 0; j < 5; j++) {
        vector<Row*> items;
        for (auto& r : panels[order[j]].rows)
            if (match(r))
                items.push_back(&r);
        anchors[j] = items.empty() ? -1 : off;
        if (items.empty())
            continue;
        float Y = y + off - scroll;
        iconCategory(order[j], x + 129, Y + 16, 10, text);
        baseText(x + 143, Y + 25, names[j], 12, text);
        int n = 0;
        for (auto* r : items) {
            float X = x + 127 + n % 2 * 183.5f, B = Y + 33 + (n / 2) * 34;
            n++;
            bool hv = hit(X, B, 177, 28);
            if (hv && click())
                toggle(*r);
            if (hv && click(2))
                binding = r;
            if (hv && click(1)) {
                openWindow(r, x, y);
            }
            float u = animated[&r->hover].run(hv), t = animated[r].run(r->on);
            if (g) {
                gradient(X, B, 177, 28, 7, 0xffffff, (62 + 42 * u) / 255, blend(0xeaf0ff, 0xe8e2f4, u),
                         (38 + 40 * u) / 255);
                strokeBox(X, B, 177, 28, 7, 0xffffff, .18 + .12 * u, .7);
            } else
                rect(X, B, 177, 28, 0xffffff, 6, (15 + 13 * u) / 255);
            baseText(X + 7, B + 16.5, binding == r ? "Press a key" : r->raw, 7, binding == r ? ac : text,
                     .85 + .15 * max(t, u));
            modernToggle(X + 152, B + 10.5, t, true);
        }
        off += 42 + 34 * ((n + 1) / 2);
    }
    if (!off)
        label(x + 143, y + 29, "No modules found", 9, text);
    limit = max(0.f, off - 319);
    pop();
    taken = !menu;
    drawWindows(g, text, ac);
}
