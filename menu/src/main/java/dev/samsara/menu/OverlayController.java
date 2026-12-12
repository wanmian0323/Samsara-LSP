package dev.samsara.menu;

import android.app.Activity;
import android.app.Application;
import android.content.Context;
import android.content.ContextWrapper;
import android.content.pm.ApplicationInfo;
import android.content.res.AssetManager;
import android.os.Bundle;
import android.view.KeyEvent;
import android.view.ViewGroup;
import android.view.Window;
import android.widget.FrameLayout;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Proxy;

/** Shared between actual injection and local preview; uses public lifecycle and window APIs. */
public final class OverlayController implements Application.ActivityLifecycleCallbacks {
    public interface Logger { void log(String message, Throwable error); }
    private final ApplicationInfo module;
    private final Logger logger;
    private Activity resumed, owner;
    private SamsaraSlot slot;
    private Window.Callback originalCallback, keyCallback;
    public OverlayController(ApplicationInfo module, Logger logger) {
        this.module = module;
        this.logger = logger;
    }
    @Override public void onActivityPostResumed(Activity activity) {
        resumed = activity;
        activity.getWindow().getDecorView().post(() -> attach(activity));
    }
    private void attach(Activity activity) {
        if (resumed != activity || activity.isDestroyed() || activity.isFinishing()) return;
        if (owner == activity && slot != null) return;
        try {
            detach();
            AssetManager assets = activity.getPackageManager().getResourcesForApplication(module).getAssets();
            Context context = new ContextWrapper(activity) {
                @Override public AssetManager getAssets() { return assets; }
            };
            slot = SamsaraSlot.injected(context, module.nativeLibraryDir);
            owner = activity;
            ((ViewGroup) activity.getWindow().getDecorView()).addView(slot, new FrameLayout.LayoutParams(-1, -1));
            slot.resume();
            Window window = activity.getWindow();
            Window.Callback delegate = window.getCallback();
            originalCallback = delegate;
            keyCallback = (Window.Callback) Proxy.newProxyInstance(getClass().getClassLoader(),
                    new Class<?>[]{Window.Callback.class}, (proxy, method, args) -> {
                        if (method.getName().equals("dispatchKeyEvent") && args != null && args.length == 1
                                && args[0] instanceof KeyEvent && owner == activity && slot != null) {
                            KeyEvent event = (KeyEvent) args[0];
                            slot.handleVolumeKey(event);
                            if (event.getAction() == KeyEvent.ACTION_DOWN && event.getRepeatCount() == 0
                                    && (event.getKeyCode() == 24 || event.getKeyCode() == 25))
                                logger.log("Volume key " + event.getKeyCode() + " forwarded", null);
                        }
                        try { return method.invoke(delegate, args); }
                        catch (InvocationTargetException error) { throw error.getCause(); }
                    });
            window.setCallback(keyCallback);
            logger.log("Attached to " + activity.getClass().getName() + "; Volume Up shows / Volume Down hides; events forwarded", null);
        } catch (Throwable error) { logger.log("Overlay attach failed", error); detach(); }
    }
    private void detach() {
        if (owner != null && owner.getWindow().getCallback() == keyCallback)
            owner.getWindow().setCallback(originalCallback);
        originalCallback = keyCallback = null;
        SamsaraSlot old = slot;
        slot = null;
        owner = null;
        if (old == null) return;
        try {
            old.pause();
            if (old.getParent() instanceof ViewGroup) ((ViewGroup) old.getParent()).removeView(old);
        } catch (Throwable error) { logger.log("Overlay detach failed", error); }
    }
    @Override public void onActivityPaused(Activity activity) {
        if (resumed == activity) resumed = null;
        if (owner == activity) detach();
    }
    @Override public void onActivityDestroyed(Activity activity) { onActivityPaused(activity); }
    @Override public void onActivityCreated(Activity a, Bundle b) {}
    @Override public void onActivityStarted(Activity a) {}
    @Override public void onActivityResumed(Activity a) {}
    @Override public void onActivityStopped(Activity a) {}
    @Override public void onActivitySaveInstanceState(Activity a, Bundle b) {}
}


