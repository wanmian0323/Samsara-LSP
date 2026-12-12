#pragma once
struct QuickRegion { Row* row; float x, y, w, h; };
vector<QuickRegion> quickRegions;
Row* quickSelected = nullptr;
float quickOriginX, quickOriginY;
bool quickMoved = false;

void drawQuickSwitches() {
    quickRegions.clear();
    if (menu || edit || opacity >= .01f) return;
    transform(1);
    alpha = 1;
    font = google;
    int count = 0;
    for (auto& panel : panels) for (auto& row : panel.rows) {
        if (row.items.empty() || row.items.back().name != "Screen Shortcut" || row.items.back().v == 0) continue;
        float unit = screenDensity / scale;
        const float w = 72 * unit, h = 26 * unit;
        if (row.quickX < 0 || row.quickY < 0) {
            int capacity = max(1, int((H - 100 * unit) / (30 * unit)));
            row.quickX = max(2.f, W / unit - 78 - (count / capacity) * 78.f);
            row.quickY = 60 + (count % capacity) * 30.f;
        }
        row.quickX = clamp(row.quickX, 2.f, max(2.f, W / unit - 74));
        row.quickY = clamp(row.quickY, 2.f, max(2.f, H / unit - 28));
        float x = row.quickX * unit, y = row.quickY * unit;
        C highlight = style() == 2 ? 0x3a85e2 : style() == 1 ? (glass() ? 0x648fe8 : 0x9747ff) : accent;
        C background = style() == 2 ? 0x0d131b : style() == 1 && glass() ? 0xeaf0ff : body;
        C text = style() == 1 && glass() ? 0x2a344a : fg;
        float radius = (style() == 2 ? 4 : 8) * unit;
        rect(x, y, w, h, background, radius, .94f);
        rect(x, y, w, h, highlight, radius, row.on ? .22f : .04f);
        outline(x, y, w, h, highlight, radius, row.on ? .9f : .35f);
        clip(x + 5 * unit, y, w - 33 * unit, h);
        label(x + 6 * unit, y + h / 2, row.name, 10 * unit, text);
        pop();
        rect(x + w - 27 * unit, y + 7 * unit, 22 * unit, 12 * unit, row.on ? highlight : 0x586168, 6 * unit);
        dot(x + w - (row.on ? 10 : 22) * unit, y + 13 * unit, 4 * unit, row.on ? 0xffffff : 0xc4c0cc);
        quickRegions.push_back({&row, x * scale, y * scale, w * scale, h * scale});
        ++count;
    }
}
void quickTouch(int action, float x, float y, float dx, float dy) {
    if (action == 0) {
        quickSelected = nullptr; quickMoved = false;
        for (auto it = quickRegions.rbegin(); it != quickRegions.rend(); ++it)
            if (x >= it->x && x < it->x + it->w && y >= it->y && y < it->y + it->h) {
                quickSelected = it->row;
                quickOriginX = quickSelected->quickX; quickOriginY = quickSelected->quickY;
                break;
            }
    } else if (action == 1 && quickSelected) {
        quickMoved = true;
        quickSelected->quickX = clamp(quickOriginX + dx / screenDensity, 2.f, max(2.f, W * scale / screenDensity - 74));
        quickSelected->quickY = clamp(quickOriginY + dy / screenDensity, 2.f, max(2.f, H * scale / screenDensity - 28));
    } else if (action == 2 || action == 3) {
        if (quickSelected && action == 2 && !quickMoved) toggle(*quickSelected);
        quickSelected = nullptr;
        saveConfiguration();
    }
}


