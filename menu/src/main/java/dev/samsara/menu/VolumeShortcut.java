package dev.samsara.menu;

/** Handles first key-down only; always forwards events for normal volume adjustment. */
public final class VolumeShortcut {
    private int pressed;
    public boolean handle(int keyCode, int action, int repeatCount, boolean canceled,
                          Runnable show, Runnable hide) {
        if (keyCode != 24 && keyCode != 25) return false;
        int bit = keyCode == 24 ? 1 : 2;
        if (action == 0) {
            if ((pressed & bit) == 0 && repeatCount == 0 && !canceled) {
                pressed |= bit;
                if (keyCode == 24) show.run(); else hide.run();
            }
        } else if (action == 1) pressed &= ~bit;
        return false; // Do not consume either key, including repeats and key-up.
    }
    public void reset() { pressed = 0; }
}
