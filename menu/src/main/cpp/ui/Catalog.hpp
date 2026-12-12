#pragma once
void init() {
#include "features.inc"
    for (auto& p : panels) for (auto& r : p.rows) {
        if (r.name == "HUD")
            hud = &r;
        if (r.name == "ClickGui")
            gui = &r;
    }
    gui->items.push_back(mode("Style", {"Opai", "Modern", "Neverlose"}));
    gui->items.push_back(mode("Interface", {"LiquidGlass", "Normal"}));
    gui->items.push_back(num("UI Scale", 1.f, .5f, 1.5f, .05f));
    gui->items.push_back(flag("Exclude From Capture", false));
    gui->items.push_back(mode("Language", {"English", "Chinese"}));
    hud->items.push_back(mode("Target Mode", {"Classic", "Opai"}));
    for (S n : {"Show Armor", "Theme Color", "Outline", "Show Win or Loss", "Health Animation", "Lowercase",
                "Show suffix", "Background", "Shadow", "Right line"})
        hud->items.push_back(flag(n, n == "Show Armor" || n == "Lowercase" || n == "Show suffix" ||
                                         n == "Background" || n == "Shadow" || n == "Right line"));
    for (auto& r : targets)
        for (S n : {"Self", "Players", "Hostile", "Angerable", "Water Creature", "Passive", "Invisible",
                    "Dead", "Sleeping", "Friends"})
            if (n != "Self" || r.name == "Visual")
                r.items.push_back(flag(n, n == "Players" || n == "Hostile" || n == "Angerable" ||
                                              n == "Water Creature" || n == "Invisible"));
    for (auto& panel : panels) for (auto& row : panel.rows) {
        row.id = row.name;
        row.items.push_back(flag("Screen Shortcut", false));
    }
}





