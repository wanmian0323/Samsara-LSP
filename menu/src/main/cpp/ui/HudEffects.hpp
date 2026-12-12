#pragma once
void islandSymbol(int k, float x, float y, C c) {
    float u = 10.5f / 24;
    auto p = [&](float X, float Y) { return pt(x + X * u, y + Y * u); };
    auto l = [&](float X, float Y) { dl->PathLineTo(p(X, Y)); };
    auto q = [&](float a, float b, float X, float Y) { dl->PathBezierQuadraticCurveTo(p(a, b), p(X, Y)); };
    auto bez = [&](float a, float b, float d, float e, float X, float Y) {
        dl->PathBezierCubicCurveTo(p(a, b), p(d, e), p(X, Y));
    };
    if (!k) {
        for (int i = 0; i < 3; i++) {
            float rot = i * PI * 2 / 3;
            dl->PathArcTo(p(12, 12), 12 * u * z, rot - PI * 2 / 3 - asinf(4.125 / 12),
                          rot - asinf(5.875 / 12));
            dl->PathArcTo(p(12, 12), 6 * u * z, rot - asinf(5.875 / 6),
                          rot - PI * 2 / 3 - asinf(4.125 / 6));
            dl->PathFillConcave(color(c));
        }
        dl->AddCircleFilled(p(12, 12), 4 * u * z, color(c));
    } else if (k == 1) {
        dl->AddCircleFilled(p(12, 7.5), 5 * u * z, color(c));
        l(3.5, 21);
        bez(3.5, 17, 6.5, 14.5, 10, 14.5);
        l(14, 14.5);
        bez(17.5, 14.5, 20.5, 17, 20.5, 21);
        q(20.5, 22, 19.5, 22);
        l(4.5, 22);
        q(3.5, 22, 3.5, 21);
        dl->PathFillConvex(color(c));
    } else if (k == 2) {
        l(8, 16.5);
        l(6.5, 16.5);
        bez(3.8, 16.5, 2.25, 15, 2.25, 12);
        bez(2.25, 9, 3.8, 7.5, 6.5, 7.5);
        l(10, 7.5);
        bez(12.8, 7.5, 14, 9, 14, 12);
        l(14, 13.25);
        dl->PathStroke(color(c), 2.5 * u * z);
        l(16, 7.5);
        l(17.5, 7.5);
        bez(20.2, 7.5, 21.75, 9, 21.75, 12);
        bez(21.75, 15, 20.2, 16.5, 17.5, 16.5);
        l(14, 16.5);
        bez(11.2, 16.5, 10, 15, 10, 12);
        l(10, 10.75);
        dl->PathStroke(color(c), 2.5 * u * z);
    } else
        for (int i = 0; i < 2; i++) {
            if (i) {
                x += 24 * u;
                y += 24 * u;
                u = -u;
            }
            l(12.5, 1);
            l(4.5, 6.5);
            l(12.5, 12);
            q(13, 12.25, 13, 11.5);
            l(13, 9);
            bez(17.5, 9, 20.5, 11.5, 21.5, 15.5);
            bez(21.5, 8.5, 18.5, 5.5, 13, 5);
            l(13, 1.5);
            q(13, .75, 12.5, 1);
            dl->PathFillConcave(color(c));
        }
}
void pencil(float x, float y) {
    rect(x, y, 26.7, 26.7, accent, 5);
    auto p = [&](float a, float b) { return pt(x + a, y + b); };
    for (auto v : {p(6.5, 16.4), p(15.7, 7.2), p(19.5, 11), p(10.3, 20.2), p(6.2, 20.5)})
        dl->PathLineTo(v);
    dl->PathFillConvex(color(0x101014));
    dl->PathLineTo(p(16.6, 6.3));
    dl->PathLineTo(p(17.4, 5.5));
    dl->PathBezierCubicCurveTo(p(20.1, 2.8), p(23.9, 6.6), p(21.2, 9.3));
    dl->PathLineTo(p(20.4, 10.1));
    dl->PathFillConvex(color(0x101014));
    rect(x + 6, y + 22, 16, 1.6, 0x101014, .5);
}
struct Health {
    float goal = 0, fill = 0, trail = 0, from = 0, tail = 0, changed = -1;
    bool damage = false;
    void update(float v) {
        if (changed < 0) {
            goal = from = tail = v;
            changed = T;
        }
        auto sample = [&]() {
            float ms = (T - changed) * 1000;
            auto response = [&](float a, float age, float decay) {
                float r = goal + (a - goal) * expf(-age / decay);
                return abs(r - goal) < .025f ? goal : r;
            };
            fill = response(from, ms, 65);
            trail = damage ? max(fill, response(tail, max(0.f, ms - 100), 220)) : fill;
        };
        sample();
        if (v != goal) {
            damage = v < fill;
            from = fill;
            tail = max(fill, trail);
            goal = v;
            changed = T;
            sample();
        }
    }
};
void healthBar(float x, float y, float w, float h, C c, float a) {
    if (w <= 0)
        return;
    w = max(1.f, roundf(w * 4)) / 4;
    if (w <= h) {
        imageUI("target-opai-bar", x, y, w, h, c, a);
        return;
    }
    float cap = floorf(h * 2) / 4;
    imageUI("target-opai-bar", x, y, cap, h, c, a, 0, .5);
    imageUI("target-opai-bar", x + cap, y, w - 2 * cap, h, c, a, .45, .55);
    imageUI("target-opai-bar", x + w - cap, y, cap, h, c, a, .5, 1);
}
