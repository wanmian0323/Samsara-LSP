package dev.samsara.menu;

import android.view.GestureDetector;
import android.view.MotionEvent;
import android.view.ViewConfiguration;

/** A tap is committed on release, so long-press and scroll never toggle a row first. */
final class TouchRouter extends GestureDetector.SimpleOnGestureListener {
    private final MenuSurface surface;
    private final GestureDetector gestures;
    private boolean dragging;
    private boolean scrolling;
    private boolean held;
    private float lastY;
    private final int slop;

    TouchRouter(MenuSurface surface) {
        this.surface = surface;
        gestures = new GestureDetector(surface.getContext(), this);
        gestures.setOnDoubleTapListener(null);
        slop = ViewConfiguration.get(surface.getContext()).getScaledTouchSlop();
    }
    boolean accept(MotionEvent event) {
        if (event.getActionMasked() == MotionEvent.ACTION_DOWN) {
            dragging = scrolling = held = false;
            lastY = event.getY();
        }
        gestures.onTouchEvent(event);
        if (event.getActionMasked() == MotionEvent.ACTION_UP ||
            event.getActionMasked() == MotionEvent.ACTION_CANCEL) {
            if (dragging)
                surface.pointer(1, event.getX(), event.getY(), 0);
            dragging = false;
        }
        return true;
    }
    @Override
    public boolean onDown(MotionEvent e) {
        surface.pointer(2, e.getX(), e.getY(), 0);
        return true;
    }
    @Override
    public void onLongPress(MotionEvent e) {
        held = true;
        surface.performHapticFeedback(android.view.HapticFeedbackConstants.LONG_PRESS);
        surface.pointer(3, e.getX(), e.getY(), 0);
    }
    @Override
    public boolean onSingleTapUp(MotionEvent e) {
        if (!held && !dragging && !scrolling) {
            surface.pointer(0, e.getX(), e.getY(), 0);
            surface.pointer(1, e.getX(), e.getY(), 0);
        }
        return true;
    }
    @Override
    public boolean onScroll(MotionEvent first, MotionEvent now, float dx, float dy) {
        if (held || first == null)
            return false;
        if (!scrolling && !dragging) {
            float x = first.getX(), y = first.getY();
            float sx = Math.abs(now.getX() - x), sy = Math.abs(now.getY() - y);
            if (Math.hypot(sx, sy) < slop)
                return true;
            dragging = surface.editing() || sx >= sy || surface.isTitle(x, y);
            scrolling = !dragging;
            if (dragging)
                surface.pointer(0, x, y, 0);
        }
        if (dragging)
            surface.pointer(2, now.getX(), now.getY(), 0);
        else
            surface.pointer(4, first.getX(), first.getY(),
                            (now.getY() - lastY) / Math.max(20f, surface.getHeight() * .08f));
        lastY = now.getY();
        return true;
    }
}
