package dev.samsara.menu;

import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.view.SurfaceControl;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

/** Optional exclusion of this module's own surface; never changes the host window flags. */
final class CaptureExclusionController implements SurfaceHolder.Callback, Runnable {
    interface Listener { void changed(String status, Throwable error); }
    private final SurfaceView view;
    private final Listener listener;
    private final Handler handler = new Handler(Looper.getMainLooper());
    private final CaptureState state = new CaptureState();
    private boolean running, requested;
    private long retryAfter;
    private Method setter;
    private String status = "off", reportedError;

    CaptureExclusionController(SurfaceView view, Listener listener) {
        this.view = view;
        this.listener = listener;
    }
    String status() { return status; }
    void start() {
        if (running) return;
        running = true;
        view.getHolder().addCallback(this);
        state.invalidate();
        scheduleNow();
    }
    void request(boolean enabled) {
        if (requested == enabled) return;
        requested = enabled;
        retryAfter = 0;
        reportedError = null;
        publish(enabled ? "pending" : "restoring", null);
        scheduleNow();
    }
    void stop() {
        running = false;
        handler.removeCallbacks(this);
        view.getHolder().removeCallback(this);
        Object old = state.appliedLayer();
        if (old instanceof SurfaceControl && ((SurfaceControl) old).isValid()) {
            try { apply((SurfaceControl) old, false); state.applied(old, false); }
            catch (Exception error) { publish("restore failed", unwrap(error)); }
        }
        state.invalidate();
    }
    private void scheduleNow() {
        if (!running) return;
        handler.removeCallbacks(this);
        handler.post(this);
    }
    @Override public void run() {
        if (!running) return;
        if (view.isAttachedToWindow() && view.getHolder().getSurface().isValid()) {
            SurfaceControl layer = view.getSurfaceControl();
            if (layer != null && layer.isValid()) {
                if (!requested && !state.shouldApply(layer, false)) publish("off", null);
                if (state.shouldApply(layer, requested) && SystemClock.uptimeMillis() >= retryAfter) {
                    try {
                        apply(layer, requested);
                        state.applied(layer, requested);
                        reportedError = null;
                        publish(requested ? "transaction submitted" : "off", null);
                    } catch (Exception error) {
                        Throwable cause = unwrap(error);
                        retryAfter = SystemClock.uptimeMillis() + 2000;
                        String key = requested + ":" + cause.getClass().getName() + ":" + cause.getMessage();
                        if (!key.equals(reportedError)) {
                            reportedError = key;
                            publish("unavailable", cause);
                        }
                    }
                }
            }
        }
        if (running) handler.postDelayed(this, 100);
    }
    private void apply(SurfaceControl layer, boolean enabled) throws Exception {
        if (setter == null) {
            setter = SurfaceControl.Transaction.class.getDeclaredMethod(
                    "setSkipScreenshot", SurfaceControl.class, boolean.class);
            setter.setAccessible(true);
        }
        try (SurfaceControl.Transaction transaction = new SurfaceControl.Transaction()) {
            setter.invoke(transaction, layer, enabled);
            transaction.apply();
        }
    }
    private static Throwable unwrap(Exception error) {
        return error instanceof InvocationTargetException && error.getCause() != null
                ? error.getCause() : error;
    }
    private void publish(String next, Throwable error) {
        if (next.equals(status) && error == null) return;
        status = next;
        listener.changed(next, error);
    }
    private void surfaceRecreated() {
        state.invalidate();
        retryAfter = 0;
        scheduleNow();
    }
    @Override public void surfaceCreated(SurfaceHolder holder) { surfaceRecreated(); }
    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) { surfaceRecreated(); }
    @Override public void surfaceDestroyed(SurfaceHolder holder) { state.invalidate(); }
}

