// Samsara 23aa1b7b, GPLv3. Generated from Java path commands by paths.py.
void iconMagnifier([[maybe_unused]] int type, float x, float y, float size, C c) {
    IconPath g{0, 0, 1, c, 1};

    g.BeginPath();
    g.StrokeWidth(std::max(0.8f, size / 9.0f));
    g.Circle(x + size * 0.4f, y + size * 0.4f, size * 0.27f);
    g.Stroke();
    g.BeginPath();
    g.MoveTo(x + size * 0.6f, y + size * 0.6f);
    g.LineTo(x + size * 0.85f, y + size * 0.85f);
    g.Stroke();
}

void iconClose([[maybe_unused]] int type, float x, float y, float size, C c) {
    IconPath g{0, 0, 1, c, 1};

    g.BeginPath();
    g.StrokeWidth(1.0f);
    g.MoveTo(x + 2.0f, y + 2.0f);
    g.LineTo(x + size - 2.0f, y + size - 2.0f);
    g.MoveTo(x + size - 2.0f, y + 2.0f);
    g.LineTo(x + 2.0f, y + size - 2.0f);
    g.Stroke();
}

void iconCategory([[maybe_unused]] int type, float x, float y, float size, C c) {
    IconPath g{0, 0, 1, c, 1};

    g.BeginPath();
    g.StrokeWidth(std::max(0.9f, size / 8.0f));
    switch (type) {
    case 0: {
        float cx = x + size * 0.5f;
        float cy = y + size * 0.5f;
        g.Circle(cx, cy, size * 0.3f);
        g.Stroke();
        g.BeginPath();
        g.MoveTo(cx, y + size * 0.05f);
        g.LineTo(cx, y + size * 0.3f);
        g.MoveTo(cx, y + size * 0.7f);
        g.LineTo(cx, y + size * 0.95f);
        g.MoveTo(x + size * 0.05f, cy);
        g.LineTo(x + size * 0.3f, cy);
        g.MoveTo(x + size * 0.7f, cy);
        g.LineTo(x + size * 0.95f, cy);
        g.Stroke();
        break;
    }
    case 1: {
        for (int i = 0; i < 2; i++) {
            float baseX = x + size * (0.15f + i * 0.38f);
            g.MoveTo(baseX, y + size * 0.18f);
            g.LineTo(baseX + size * 0.32f, y + size * 0.5f);
            g.LineTo(baseX, y + size * 0.82f);
        }
        g.Stroke();
        break;
    }
    case 3: {
        g.Ellipse(x + size * 0.5f, y + size * 0.5f, size * 0.45f, size * 0.28f);
        g.Stroke();
        g.BeginPath();
        g.Circle(x + size * 0.5f, y + size * 0.5f, size * 0.12f);
        g.Fill();
        break;
    }
    case 2: {
        g.Circle(x + size * 0.5f, y + size * 0.3f, size * 0.16f);
        g.Stroke();
        g.BeginPath();
        g.Arc(x + size * 0.5f, y + size * 0.88f, size * 0.32f, 3.5308f, 5.8936f, 1);
        g.Stroke();
        break;
    }
    default: {
        g.BeginPath();
        for (int i = 0; i < 3; i++) {
            g.Circle(x + size * (0.2f + i * 0.3f), y + size * 0.5f, size * 0.09f);
        }
        g.Fill();
    }
    }
}

void iconFolder([[maybe_unused]] int type, float x, float y, float size, C c) {
    IconPath g{0, 0, 1, c, 1};

    g.BeginPath();
    g.StrokeWidth(std::max(0.9f, size / 8.0f));
    g.MoveTo(x + size * 0.12f, y + size * 0.78f);
    g.LineTo(x + size * 0.12f, y + size * 0.24f);
    g.LineTo(x + size * 0.38f, y + size * 0.24f);
    g.LineTo(x + size * 0.5f, y + size * 0.4f);
    g.LineTo(x + size * 0.88f, y + size * 0.4f);
    g.LineTo(x + size * 0.88f, y + size * 0.78f);
    g.ClosePath();
    g.Stroke();
}

void iconNeverlose([[maybe_unused]] int type, float x, float y, float size, C c) {
    IconPath g{x, y, size / 16, c, 1.7f};
    switch (type) {
    case 0:
    case 1: {
        g.Circle(0, 0, 5.5f);
        if (type == 0) {
            g.MoveTo(-8, 0);
            g.LineTo(-3, 0);
            g.MoveTo(3, 0);
            g.LineTo(8, 0);
            g.MoveTo(0, -8);
            g.LineTo(0, -3);
            g.MoveTo(0, 3);
            g.LineTo(0, 8);
        } else {
            g.MoveTo(0, 0);
            g.LineTo(4, -4);
        }
        break;
    }
    case 2: {
        g.MoveTo(-7, 0);
        g.LineTo(7, 0);
        g.MoveTo(0, -7);
        g.LineTo(0, 7);
        for (int i = 0; i < 4; i++) {
            double angle = i * 3.141592653589793 / 2;
            float ax = (float)std::cos(angle), ay = (float)std::sin(angle);
            g.MoveTo(ax * 4 - ay * 2, ay * 4 + ax * 2);
            g.LineTo(ax * 7, ay * 7);
            g.LineTo(ax * 4 + ay * 2, ay * 4 - ax * 2);
        }
        break;
    }
    case 3: {
        g.Circle(0, -4, 3);
        g.MoveTo(-6, 7);
        g.LineTo(-6, 4);
        g.BezierTo(-6, -1, 6, -1, 6, 4);
        g.LineTo(6, 7);
        g.ClosePath();
        break;
    }
    case 4: {
        g.MoveTo(-8, 0);
        g.BezierTo(-3, -7, 3, -7, 8, 0);
        g.BezierTo(3, 7, -3, 7, -8, 0);
        g.Circle(0, 0, 2.5f);
        break;
    }
    case 5: {
        g.MoveTo(-6, -6);
        g.LineTo(6, 6);
        g.MoveTo(6, -6);
        g.LineTo(-6, 6);
        g.MoveTo(-7, -3);
        g.LineTo(-3, -7);
        g.MoveTo(3, -7);
        g.LineTo(7, -3);
        g.MoveTo(-7, 3);
        g.LineTo(-3, 7);
        g.MoveTo(3, 7);
        g.LineTo(7, 3);
        break;
    }
    case 6: {
        for (int i = -1; i <= 1; i++) {
            g.MoveTo(i * 5, -7);
            g.LineTo(i * 5, 7);
        }
        g.Circle(-5, -2, 2);
        g.Circle(0, 3, 2);
        g.Circle(5, -4, 2);
        break;
    }
    case 7: {
        for (int i = 0; i < 8; i++) {
            double angle = i * 3.141592653589793 / 4;
            float ax = (float)std::cos(angle), ay = (float)std::sin(angle);
            g.MoveTo(ax * 5, ay * 5);
            g.LineTo(ax * 7, ay * 7);
        }
        g.Circle(0, 0, 5);
        g.Circle(0, 0, 2);
        break;
    }
    case 8: {
        g.Circle(-1, -1, 5);
        g.MoveTo(3, 3);
        g.LineTo(7, 7);
        break;
    }
    case 9: {
        g.RoundedRect(-6, -6, 12, 12, 1);
        g.Rect(-3, -6, 6, 4);
        g.Rect(-3, 1, 6, 5);
        break;
    }
    default: {
    }
    }
    g.Stroke();
}
