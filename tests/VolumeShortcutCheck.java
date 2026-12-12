import dev.samsara.menu.VolumeShortcut;
public final class VolumeShortcutCheck {
    private static int shown, hidden;
    private static final Runnable show = () -> shown++;
    private static final Runnable hide = () -> hidden++;
    private static void check(boolean condition, String name) {
        if (!condition) throw new AssertionError(name);
        System.out.println("PASS " + name);
    }
    public static void main(String[] args) {
        VolumeShortcut shortcut = new VolumeShortcut();
        check(!shortcut.handle(24, 0, 0, false, show, hide) && shown == 1, "volume up shows and is forwarded");
        shortcut.handle(24, 0, 1, false, show, hide);
        shortcut.handle(24, 0, 8, false, show, hide);
        shortcut.handle(24, 0, 0, false, show, hide);
        check(shown == 1, "long press and duplicate down do not retrigger");
        check(!shortcut.handle(24, 1, 0, false, show, hide), "key up forwarded");
        shortcut.handle(24, 0, 0, false, show, hide);
        check(shown == 2, "next physical press works");
        check(!shortcut.handle(25, 0, 0, false, show, hide) && hidden == 1, "volume down hides and is forwarded");
        shortcut.handle(25, 0, 3, false, show, hide);
        check(hidden == 1, "down repeat does not retrigger");
        shortcut.handle(25, 1, 0, true, show, hide);
        shortcut.handle(25, 0, 0, true, show, hide);
        check(hidden == 1, "canceled event does not hide again");
        check(!shortcut.handle(4, 0, 0, false, show, hide), "unrelated key forwarded");
        shortcut.reset();
        shortcut.handle(25, 0, 0, false, show, hide);
        check(hidden == 2, "pause reset permits next press");
    }
}
