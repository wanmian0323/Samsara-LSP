#pragma once
void drawHUD() {
    static float visibility[6] = {};
    while (!notices.empty() && T - notices.front().born >= notices.front().life)
        notices.erase(notices.begin());
    if (edit) {
        rect(0, 0, W, H, 0x080c1e, 0, .35);
        label(cx, H - 48, "Drag widgets | Volume Up: Menu | Volume Down: Hide", 10, 0xffffff, 1, .5);
    }
    for (int i = 0; i < 6; i++) {
        auto& b = widgets[i];
        auto& s = hud->items[i];
        float v = ease(visibility[i], edit || (hud->on && s.v), 15);
        if (v < .005f)
            continue;
        alpha = v;
        if (i == 0) {
            static Spring sw{222}, sh{23}, sy{21};
            float old = b.w;
            font = bold;
            float idle = 77.5f + 3 * (2 + width("  ·  ", 8)) + width("Opai", 8) + width("Player", 8) +
                         width("singleplayer", 8) +
                         width(to_string(int(ImGui::GetIO().Framerate)) + " fps", 8);
            font = google;
            float wide = 128, tall = 0;
            for (auto& n : notices) {
                wide = max(wide, width(n.text, 9) + 46);
                tall += n.kind == 1 ? 50 : n.kind == 2 ? 48 : 36;
            }
            b.w = sw.run(tall ? wide : idle);
            b.x += (old - b.w) / 2;
            b.h = sh.run(tall ? tall : 23);
            float top = sy.value;
            b.y += sy.run(tall ? 15 : 21) - top;
        }
        b.x = clamp(b.x, 0.f, W - b.w);
        b.y = clamp(b.y, 0.f, H - b.h);
        if (edit && (hit(b.x, b.y, b.w, b.h) || drag == i + 10)) {
            grab(i + 10, b.x, b.y, b.w, b.h);
            if (click(1))
                s.v = !s.v;
        }
        float x = b.x, y = b.y + (1 - v) * 9;
        if (edit) {
            dl->AddRect(pt(x - 2, y - 2), pt(x + b.w + 2, y + b.h + 2), color(s.v ? accent : 0xff8679),
                        4 * z, 1.2f * z);
            label(x, y < 16 ? y + b.h + 9 : y - 10, s.name + (s.v ? "" : "   (off)"), 8);
        }
        widget(i, b, x, y, v);
    }
    alpha = 1;
}

