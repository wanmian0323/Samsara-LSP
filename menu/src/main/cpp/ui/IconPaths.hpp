#pragma once
struct IconPath {
    float ox, oy, k;
    C c;
    float stroke;
    vector<array<float, 3>> circles;
    ImVec2 P(float x, float y) { return pt(ox + x * k, oy + y * k); }
    float weight() { return stroke * k * z; }
    void BeginPath() {
        dl->PathClear();
        circles.clear();
    }
    void StrokeWidth(float v) { stroke = v; }
    void MoveTo(float x, float y) {
        Stroke();
        dl->PathLineTo(P(x, y));
    }
    void LineTo(float x, float y) { dl->PathLineTo(P(x, y)); }
    void BezierTo(float a, float b, float d, float e, float x, float y) {
        dl->PathBezierCubicCurveTo(P(a, b), P(d, e), P(x, y));
    }
    void Arc(float x, float y, float r, float a, float b, int) { dl->PathArcTo(P(x, y), r * k * z, a, b); }
    void ClosePath() { dl->PathStroke(color(c), weight(), ImDrawFlags_Closed); }
    void Circle(float x, float y, float r) {
        if (dl->_Path.Size > 1)
            Stroke();
        circles.push_back({x, y, r});
    }
    void Ellipse(float x, float y, float rx, float ry) {
        dl->AddEllipse(P(x, y), V(rx * z * k, ry * z * k), color(c), 0, 0, weight());
    }
    void RoundedRect(float x, float y, float w, float h, float r) {
        dl->AddRect(P(x, y), P(x + w, y + h), color(c), r * k * z, weight());
    }
    void Rect(float x, float y, float w, float h) { RoundedRect(x, y, w, h, 0); }
    void Stroke() {
        for (auto p : circles)
            dl->AddCircle(P(p[0], p[1]), p[2] * k * z, color(c), 0, weight());
        circles.clear();
        if (dl->_Path.Size > 1)
            dl->PathStroke(color(c), weight());
    }
    void Fill() {
        for (auto p : circles)
            dl->AddCircleFilled(P(p[0], p[1]), p[2] * k * z, color(c));
        circles.clear();
    }
};
#include "IconPaths.inc"
void gradient(float x, float y, float w, float h, float r, C A, float a, C B, float b, bool vertical = true,
              int flags = 0) {
    auto base = pt(x, y);
    int lo = dl->VtxBuffer.Size;
    dl->AddRectFilled(base, pt(x + w, y + h), 0xffffffff, r * z, flags);
    for (int i = lo; i < dl->VtxBuffer.Size; i++) {
        auto& v = dl->VtxBuffer[i];
        float t = clamp(vertical ? (v.pos.y - base.y) / (z * h) : (v.pos.x - base.x) / (z * w), 0.f, 1.f);
        v.col = color(blend(A, B, t), (a + (b - a) * t) * ((v.col >> 24) / 255.f));
    }
}
void strokeBox(float x, float y, float w, float h, float r, C c, float a, float weight) {
    dl->AddRect(pt(x, y), pt(x + w, y + h), color(c, a), r * z, weight * z);
}
void glassPanel(float x, float y, float w, float h, float r, float a) {
    gradient(x, y, w, h, r, 0xf3f7ff, .14 * a, 0xe7d9ef, .11 * a);
    gradient(x, y, w, h, r, 0xf9fcff, .06 * a, 0xe8d7f0, .08 * a);
    gradient(x + 1, y + 1, w - 2, min(h * .34f, 28.f), max(1.f, r - 1), 0xffffff, .12 * a, 0xffffff, 0,
             true, ImDrawFlags_RoundCornersTop);
    strokeBox(x + .75, y + .75, w - 1.5, h - 1.5, max(1.f, r - .75f), 0xffffff, .52 * a, 1);
}
void glassSidebar(float x, float y, float w, float h) {
    gradient(x, y, w, h, 12, 0xf6faff, .1, 0xdde7f5, .14, false);
    gradient(x + w - 8, y + 3, 8, h - 6, 2, 0xffffff, 0, 0xffffff, .12, false);
    line(x + w - .5, y + 10, x + w - .5, y + h - 10, 0xffffff, .75, .28);
    line(x + w + .5, y + 12, x + w + .5, y + h - 12, 0x46536b, .65, .1);
}
void modernToggle(float x, float y, float t, bool card) {
    bool g = glass();
    float w = card ? 14.5 : 13, h = card ? 7 : 8;
    rect(x, y, w, h, blend(g ? 0x5d687c : 0x565b64, g ? 0x6a98e7 : 0x9747ff, t), h / 2,
         g ? (192 + 63 * t) / 255 : 1);
    if (g)
        strokeBox(x, y, w, h, h / 2, blend(0x333f53, 0x6a98e7, t), (128 - 46 * t) / 255, .65);
    float p = x + 1 + t * 5;
    rect(p, y + 1, w - 7, h - 2, 0xffffff, (h - 2) / 2);
    if (g)
        strokeBox(p, y + 1, w - 7, h - 2, (h - 2) / 2, 0x445066, 77.f / 255, .55);
}
void baseText(float x, float y, S s, float size, C c, float a = 1, float anchor = 0) {
    s = translated(s);
    auto face = textFace(s);
    if (face == zhFace)
        size = max(size, 8.2f);
    auto f = face->GetFontBaked(size * z);
    dl->AddText(face, size * z,
                pt(x - anchor * face->CalcTextSizeA(size * z, 9999, 0, s.c_str()).x / z, y - f->Ascent / z),
                color(c, a), s.c_str());
}
