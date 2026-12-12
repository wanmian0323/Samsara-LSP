#pragma once
void scene() {
    auto grad = [](float y, float h, C a, C b) {
        dl->AddRectFilledMultiColor(pt(0, y), pt(W, y + h), color(a), color(a), color(b), color(b));
    };
    float horizon = H * .62f;
    grad(0, horizon, 0x455c9b, 0xffb589);
    grad(horizon, H - horizon, 0xbb8997, 0x283d64);
    for (int j = 10; j > 0; j--)
        dot(W * .77f, H * .40f, 25 + j * 6, 0xffbd7c, .045f);
    rect(W * .77f - 19, H * .4f - 19, 38, 38, 0xffedbd);
    for (int i = 0; i < 29; i++) {
        float x = fmodf(i * 127.f + T * 1.9f, W + 120) - 120, y = 20 + (i * 71) % 123;
        rect(x, y, 36 + i % 5 * 12, 3 + i % 4 * 2, 0xffddcd, 0, .18f);
    }
    for (int k = 0; k < 3; k++)
        for (int i = 0; i < W / 6 + 1; i++) {
            float x = i * 6, hh = abs(x / W - .58f) * 120 + 22 * sin(x * .018f + k * 8) +
                                  10 * sin(x * .051f + k) + 4 * cos(i * 2.f) + 45 - k * 28;
            hh = floorf(hh / 5) * 5;
            if (hh > 0)
                rect(x, horizon - hh, 6.1f, hh, k == 0 ? 0x987993 : k == 1 ? 0x605f80 : 0x394967);
        }
    for (int i = 0; i < 260; i++) {
        float y = horizon + fmodf(i * 43.37f, H - horizon);
        rect(fmodf(i * 73.65f, W) + 3 * sin(T + i), y, 6 + i % 31, 1, 0xffdebd, 0, .09f);
        rect(W * .77f + sin(i * 16.f) * 32 + sin(T + i) * 4, y, 6 + i % 24, 1, 0xffcb94, 0, .35f);
    }
    for (int i = 0; i < W / 12 + 1; i++) {
        float x = i * 12,
              y = H - floorf((H * .09f + abs(x / W - .56f) * H * .24f + 12 * sin(i * .3f)) / 8) * 8;
        rect(x, y, 12, H - y, 0x192b40);
        rect(x, y, 12, 5, 0x364858);
        if ((x < W * .23f || x > W * .87f) && i % 3 == 0) {
            float u = 4 + i * 7 % 9;
            rect(x, y - u * 9, u, u * 9, 0x182639);
            for (int j = 0; j < 9; j++) {
                float w = u * (1 + j / 3);
                rect(x - w, y - u * (11 - j), 2 * w + u, u + .1f, 0x20364a);
            }
        }
    }
    line(cx - 4, H / 2, cx + 4, H / 2, 0xffffff);
    line(cx, H / 2 - 4, cx, H / 2 + 4, 0xffffff);
    float x = cx - 91, y = H - 25;
    rect(x, y, 182, 22, 0x12151d, 1, .75);
    for (int i = 0; i < 9; i++)
        dl->AddRect(pt(x + 1 + 20 * i, y + 1), pt(x + 21 + 20 * i, y + 21), color(i ? 0x707079 : 0xffffff),
                    0, 1.5f);
    rect(x, y - 5, 182, 2, 0x111521);
    rect(x, y - 5, 114, 2, 0x90c240);
    for (int i = 0; i < 10; i++) {
        float X = x + 8 * i;
        dot(X + 2, y - 12, 2, 0xe94b52);
        dot(X + 5, y - 12, 2, 0xe94b52);
        dl->AddTriangleFilled(pt(X, y - 12), pt(X + 7, y - 12), pt(X + 3.5f, y - 7), color(0xe94b52));
    }
}
