package dev.samsara.menu;
import android.content.res.AssetManager;
import java.io.File;
/** Renderer calls only after the module thread has loaded the library. */
final class NativeBridge {
    private static boolean loaded;
    static synchronized void ensureLoaded() { ensureLoaded(null); }
    static synchronized void ensureLoaded(String directory) {
        if (loaded) return;
        File library = directory == null ? null : new File(directory, "libsamsara_ui.so");
        if (library != null && library.isFile()) System.load(library.getAbsolutePath());
        else System.loadLibrary("samsara_ui");
        loaded = true;
    }
    static native boolean create(AssetManager assets, String files, boolean demo);
    static native int frame(int width, int height, float dt, float density);
    static native void pointer(int action, float x, float y, float amount);
    static native void command(int command);
    static native void search(String value);
    static native float[] quickRegions();
    static native void quickTouch(int action, float x, float y, float dx, float dy);
    private NativeBridge() {}
}


