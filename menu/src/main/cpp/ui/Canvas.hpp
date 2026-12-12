#pragma once
float ease(float& a, float b, float k = 30) {
    a = b + (a - b) * expf(-dt * k);
    if (abs(a - b) < .0005f)
        a = b;
    return a;
}
ImVec2 pt(float x, float y) {
    return V((x - cx) * z + cx * scale, (y - cy) * z + cy * scale);
}
C color(C c, float a = 1) {
    return IM_COL32((c >> 16) & 255, (c >> 8) & 255, c & 255, int(255 * clamp(alpha * a, 0.f, 1.f)));
}
C blend(C a, C b, float t) {
    C c = 0;
    for (int i : {0, 8, 16})
        c |= C(((a >> i) & 255) * (1 - t) + ((b >> i) & 255) * t + .5f) << i;
    return c;
}
void rect(float x, float y, float w, float h, C c, float r = 0, float a = 1, int flags = 0) {
    if (w > 0 && h > 0 && a > 0)
        dl->AddRectFilled(pt(x, y), pt(x + w, y + h), color(c, a), r * z, flags);
}
void line(float x, float y, float X, float Y, C c, float w = 1, float a = 1) {
    dl->AddLine(pt(x, y), pt(X, Y), color(c, a), z * w);
}
void dot(float x, float y, float r, C c, float a = 1) {
    dl->AddCircleFilled(pt(x, y), r * z, color(c, a));
}
float width(const S& src, float size) {
    if (!isfinite(size) || size <= 0 || !isfinite(z) || z <= 0) return 0;
    auto s = translated(src);
    return textFace(s)->CalcTextSizeA(size * z, 9999, 0, s.c_str()).x / z;
}
void label(float x, float y, S s, float size = 8.3, C c = 0xe4e1e6, float a = 1, float align = 0) {
    if (!isfinite(size) || size <= 0 || !isfinite(z) || z <= 0) return;
    s = translated(s);
    auto face = textFace(s);
    float fs = size * z;
    dl->AddText(face, fs, pt(x - align * width(s, size), y - fs / (2 * z)), color(c, a), s.c_str());
}
void clip(float x, float y, float w, float h) {
    dl->PushClipRect(pt(x, y), pt(x + w, y + h), true);
}
void pop() {
    dl->PopClipRect();
}
bool hit(float x, float y, float w, float h) {
    auto p = ImGui::GetMousePos(), lo = dl->GetClipRectMin(), hi = dl->GetClipRectMax();
    return !taken && mx >= x && mx < x + w && my >= y && my < y + h && p.x >= lo.x && p.x < hi.x &&
           p.y >= lo.y && p.y < hi.y;
}
bool click(int b = 0) {
    return ImGui::IsMouseClicked(b);
}
void transform(float s) {
    float safeScale = isfinite(scale) && scale > 0 ? scale : 1.f;
    z = safeScale * (isfinite(s) && s > 0 ? s : 1.f);
    auto p = ImGui::GetMousePos();
    mx = (p.x - cx * scale) / z + cx;
    my = (p.y - cy * scale) / z + cy;
}
void grab(int id, float& x, float& y, float w, float h) {
    if (click() && drag < 0) {
        drag = id;
        dx = mx - x;
        dy = my - y;
    }
    if (drag == id) {
        x = clamp(mx - dx, 1.f, max(1.f, W - w - 1));
        y = clamp(my - dy, 1.f, max(1.f, H - h - 1));
    }
}

