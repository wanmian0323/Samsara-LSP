package dev.samsara.lsp;

import android.app.Application;
import android.app.Instrumentation;
import android.util.Log;
import dev.samsara.menu.OverlayController;
import io.github.libxposed.api.XposedModule;

/** Modern libxposed entry; no legacy XposedBridge references. */
public final class MenuEntry extends XposedModule {
    private static final String HOST = "com.miHoYo.Yuanshen";
    private boolean targetProcess, installed;
    @Override public void onModuleLoaded(ModuleLoadedParam param) {
        targetProcess = HOST.equals(param.getProcessName());
        if (targetProcess) log(Log.INFO, "Samsara", "Modern module loaded: " + getFrameworkName()
                + " " + getFrameworkVersion() + "; API=" + getApiVersion());
    }
    @Override public void onPackageReady(PackageReadyParam param) {
        if (!targetProcess || installed || !HOST.equals(param.getPackageName())) return;
        try {
            hook(Instrumentation.class.getDeclaredMethod("callApplicationOnCreate", Application.class))
                    .intercept(chain -> {
                        Application app = (Application) chain.getArg(0);
                        if (HOST.equals(app.getPackageName())) {
                            try {
                                app.registerActivityLifecycleCallbacks(new OverlayController(
                                        getModuleApplicationInfo(), (message, error) -> {
                                            if (error == null) log(Log.INFO, "Samsara", message);
                                            else log(Log.ERROR, "Samsara", message, error);
                                        }));
                                log(Log.INFO, "Samsara", "Activity callbacks registered for " + HOST);
                            } catch (Throwable error) {
                                log(Log.ERROR, "Samsara", "Cannot register overlay", error);
                            }
                        }
                        return chain.proceed();
                    });
            installed = true;
            log(Log.INFO, "Samsara", "Modern hook installed for " + HOST);
        } catch (Throwable error) {
            log(Log.ERROR, "Samsara", "Cannot install lifecycle hook", error);
        }
    }
}
