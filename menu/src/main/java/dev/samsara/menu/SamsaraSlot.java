package dev.samsara.menu;

import android.app.AlertDialog;
import android.content.Context;
import android.view.KeyEvent;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.Toast;

/** Transparent surface. All UI choices live inside the menu. */
public final class SamsaraSlot extends FrameLayout {
    private final boolean standalone;
    private final VolumeShortcut shortcut = new VolumeShortcut();
    private MenuSurface surface;
    private boolean injected, searching, zh = true;
    private AlertDialog search;
    public SamsaraSlot(Context context, boolean standalone) {
        super(context);
        this.standalone = standalone;
        setImportantForAccessibility(IMPORTANT_FOR_ACCESSIBILITY_YES);
    }
    public static SamsaraSlot injected(Context context) { return injected(context, null); }
    public static SamsaraSlot injected(Context context, String nativeLibraryDir) {
        NativeBridge.ensureLoaded(nativeLibraryDir);
        SamsaraSlot slot = new SamsaraSlot(context, false);
        slot.injected = true;
        return slot;
    }
    public boolean acceptSamsaraMenuV1() { return false; }
    @Override protected void onAttachedToWindow() {
        super.onAttachedToWindow();
        if (surface != null) return;
        if (!standalone && !injected && !acceptSamsaraMenuV1()) {
            setVisibility(GONE);
            return;
        }
        surface = new MenuSurface(getContext(), standalone, this::update);
        addView(surface, new LayoutParams(-1, -1));
        update(1);
    }
    private void update(int state) {
        if (state == -1) {
            Toast.makeText(getContext(), "Samsara: UI initialization failed", Toast.LENGTH_LONG).show();
            setContentDescription("Samsara initialization failed");
            return;
        }
        zh = (state & 1) != 0;
        String[] styles = {"Opai", "Modern", "Neverlose"};
        setContentDescription("Samsara menu " + ((state & 6) != 0 ? "shown" : "hidden")
                + "; UI=" + styles[(state >> 3) & 3]
                + "; Capture=" + (surface == null ? "off" : surface.captureStatus()));
        boolean focus = (state & 32) != 0;
        if (focus && !searching && isAttachedToWindow()) searchDialog();
        searching = focus;
    }
    public boolean handleVolumeKey(KeyEvent event) {
        return shortcut.handle(event.getKeyCode(), event.getAction(), event.getRepeatCount(),
                event.isCanceled(), () -> setMenuVisible(true), () -> setMenuVisible(false));
    }
    public void setMenuVisible(boolean show) {
        if (search != null) search.dismiss();
        if (surface != null) surface.command(show ? 15 : 14);
    }
    public void toggleMenu() {
        if (search != null) search.dismiss();
        if (surface != null) surface.command(13);
    }
    private void searchDialog() {
        EditText input = new EditText(getContext());
        input.setSingleLine();
        search = new AlertDialog.Builder(getContext()).setView(input)
                .setTitle(zh ? "搜索模块" : "Search modules")
                .setPositiveButton(android.R.string.ok, (d, w) -> surface.search(input.getText().toString()))
                .setNeutralButton(zh ? "清空" : "Clear", (d, w) -> surface.search(""))
                .setNegativeButton(android.R.string.cancel, null).create();
        search.setOnKeyListener((dialog, code, event) -> handleVolumeKey(event));
        search.setOnDismissListener(dialog -> { search = null; surface.command(8); });
        search.show();
        input.requestFocus();
    }
    public boolean closeMenu() {
        if (surface == null || !surface.visibleMenu()) return false;
        toggleMenu();
        return true;
    }
    public void pause() {
        shortcut.reset();
        if (search != null) search.dismiss();
        if (surface != null) { surface.command(7); surface.onPause(); }
    }
    public void resume() { if (surface != null) surface.onResume(); }
}


