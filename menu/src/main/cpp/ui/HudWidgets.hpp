#pragma once
struct Spring {
    float value, velocity = 0;
    float run(float target) {
        float d = value - target, b = (velocity + 8.7f * d) / 8, c = cosf(8 * dt), s = sinf(8 * dt),
              e = expf(-8.7f * dt), a = d * c + b * s;
        velocity = e * (-8.7f * a + 8 * (-d * s + b * c));
        return value = target + e * a;
    }
};
S rowText(Row& r) {
    S s = translated(r.name);
    if (hud->items[15].v)
        for (auto& it : r.items)
            if (it.type == 2) {
                s += "  " + translated(it.options[int(it.v)]);
                break;
            }
    if (hud->items[14].v && !hud->items[6].v)
        for (char& c : s)
            c = char(tolower((unsigned char)c));
    return s;
}
void widget(int i, Box& b, float x, float y, float v) {
    auto& opt = hud->items;
    if (i != 1 && i != 2) {
        float r = i == 0 ? 8.5 : i == 5 ? 7.5 : i == 4 ? 6 : 7;
        frost(x, y, b.w, b.h, r);
        if (i == 3) {
            if (chinese) {
                // Use a blank UV span in the source header, without modifying the original PNG.
                imageUI("inventory", x - 8, y - 8, 13, 96, 0xffffff, 1, 0, 13.f / 198);
                imageUI("inventory", x + 5, y - 8, 48, 96, 0xffffff, 1, 70.f / 198, 118.f / 198);
                imageUI("inventory", x + 53, y - 8, 137, 96, 0xffffff, 1, 61.f / 198, 1);
                label(x + 6, y + 9, "背包", 10, 0xffffff);
            } else
                imageUI("inventory", x - 8, y - 8, 198, 96);
        } else if (i == 5)
            imageUI("session", x - 8, y - 8, 160, 65);
        else if (i == 4 && opt[8].v)
            imageUI("target-opai", x - 8, y - 8, 138, 56);
        else
            rect(x, y, b.w, b.h, 0, r, .596);
    }
    if (i == 0) {
        clip(x, y, b.w, b.h);
        if (!notices.empty()) {
            float Y = y;
            for (auto& n : notices) {
                float age = T - n.born, a = clamp(min(age, n.life - age) * 5, 0.f, 1.f);
                dot(x + 18, Y + 18, 10, accent, a);
                line(x + 14, Y + 18, x + 17, Y + 21, ink, 1.5, a);
                line(x + 17, Y + 21, x + 23, Y + 15, ink, 1.5, a);
                if (!n.kind) {
                    label(x + 36, Y + 13, "Samsara", 10, fg, a);
                    label(x + 36, Y + 25, n.text, 9, accent, a);
                    Y += 36;
                } else {
                    float progress = min(1.f, age / 2.2f);
                    label(x + 36, Y + 13, n.text, 9, fg, a);
                    label(x + 36, Y + 25,
                          n.kind == 1 ? to_string(64 - int(progress * 32)) + " blocks"
                                      : "Break Progress: " + to_string(int(progress * 100)) + "%",
                          8, fg, a);
                    rect(x + 8, Y + 36, b.w - 16, 4, 0x454553, 2, a);
                    rect(x + 8, Y + 36, (b.w - 16) * progress, 4, accent, 2, a);
                    Y += n.kind == 1 ? 50 : 48;
                }
            }
        } else {
            float X = x + 9;
            font = bold;
            for (int k = 0; k < 4; k++) {
                S val = k == 0   ? "Opai"
                        : k == 1 ? "Player"
                        : k == 2 ? "singleplayer"
                                 : to_string(int(ImGui::GetIO().Framerate)) + " fps";
                C col = k ? 0xe4e1e6 : 0xbbc3ff;
                islandSymbol(k, X, y + 6.25, col);
                label(X + 14, y + 11.5, val, 8, col);
                X += width(val, 8) + 14;
                if (k < 3) {
                    label(X + 1.25, y + 11.5, "  ·  ", 8);
                    X += 2 + width("  ·  ", 8);
                }
            }
            font = google;
        }
        pop();
    } else if (i == 1) {
        font = opt[6].v ? bold : google;
        vector<Row*> rows;
        for (auto& p : panels)
            for (auto& r : p.rows)
                if (r.active > .01f && &r != hud)
                    rows.push_back(&r);
        sort(rows.begin(), rows.end(),
             [](Row* a, Row* b) { return width(rowText(*a), 9) > width(rowText(*b), 9); });
        float Y = y;
        for (auto r : rows) {
            if (Y > H - 12)
                break;
            S s = rowText(*r);
            float w = width(s, 9) + 12, X = x + b.w - w * r->active;
            alpha = v * r->active;
            bool op = opt[6].v;
            if (opt[16].v)
                rect(X, Y, w, 12, 0x080910, 0, .6);
            if (op ? opt[18].v : opt[7].v != 2)
                rect(X + ((op || opt[7].v) ? w - 1 : 0), Y, 1, 12, accent);
            if (op && opt[17].v)
                label(X + 6, Y + 7, s, 9, 0, .55);
            label(X + 5, Y + 6, s, 9, blend(accent, 0xffffff, .24f + .2f * sin(T * 2 - Y * .04f)));
            Y += 12 * r->active;
        }
        b.h = max(15.f, Y - y);
        font = google;
    } else if (i == 2) {
        potion(x, y, 0);
        potion(x, y + 35.6f, 1);
    } else if (i == 3) {
        // Minecraft supplies ItemStack textures and itemDecorations. No sample textures.
    } else if (i == 4) {
        static float hp = .94, trail = .94;
        float dest = .94f - .13f * (int(T / 2) % 6);
        bool op = opt[8].v;
        static Health health;
        health.update(dest * 20);
        float f = op ? health.fill / 20 : ease(hp, dest, opt[13].v ? 10 : 1000);
        ease(trail, dest, 3);
        C bar = op || opt[10].v ? accent : blend(0xe34848, 0x62dd84, f);
        if (opt[11].v)
            dl->AddRect(pt(x, y), pt(x + b.w, y + b.h), color(accent), z * 7, z);

        float X = x + (op ? 32 : 41);
        label(X, y + 9, "Player", 9);
        char hpLabel[24];
        snprintf(hpLabel, sizeof hpLabel, "%.1f", f * 20);
        S number = hpLabel;
        if (number.size() > 2 && number.substr(number.size() - 2) == ".0")
            number.resize(number.size() - 2);
        if (op)
            label(X + width("Player", 9) + 1.5, y + 9, number, 9, accent);
        else
            label(x + b.w - 6, y + 9, "HP: " + number, 8.5, bar, 1, 1);
        if (opt[12].v)
            label(x + b.w - 8, y + 21, f < .6 ? "W" : "L", 8, f < .6 ? 0x62dd84 : 0xff7166, 1, 1);
        float left = op ? x + 3 : X, w = x + b.w - left - 3;
        if (op) {
            healthBar(x + 3, y + 32, b.w - 7, 5, 0, .4);
            healthBar(x + 3, y + 31.25, (b.w - 7) * health.trail / 20, 4.5, 0xffffff, .4);
            healthBar(x + 3, y + 31.25, (b.w - 7) * f, 4.5, accent, 1);
        } else {
            rect(left, y + 32, w, 5, 0, 2, .4);
            rect(left, y + 31.25, w * trail, 4.5, 0xffffff, 2, .4);
            rect(left, y + 31.25, w * f, 4.5, bar, 2);
        }
    } else {
        int total = int(T), hours = total / 3600, m = total / 60 % 60;
        S elapsed = (hours ? to_string(hours) + "h " : "") + (hours || m ? to_string(m) + "m " : "") +
                    to_string(total % 60) + "s";
        if (chinese)
            elapsed = (hours ? to_string(hours) + "时" : "") + (hours || m ? to_string(m) + "分" : "") +
                      to_string(total % 60) + "秒";
        font = product;
        label(x + 50, y + 13, "Time elapsed " + elapsed, 9.2, 0xaaaaaa);
        imageUI("session-skull", x + 50, y + 28, 8, 8);
        label(x + 62, y + 28.5, "6 kills", 9.2, 0xffffff);
        float X = x + 72 + width("6 kills", 9.2);
        imageUI("session-wins", X, y + 28.5, 6, 6);
        label(X + 11, y + 28.5, "2 wins", 9.2, 0xffffff);
        font = google;
    }
}
