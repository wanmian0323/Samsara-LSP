package dev.samsara.menu;

import android.content.Context;
import android.graphics.PixelFormat;
import android.opengl.GLSurfaceView;
import android.view.MotionEvent;
import java.io.File;
import java.util.function.IntConsumer;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

final class MenuSurface extends GLSurfaceView implements GLSurfaceView.Renderer {
    private final TouchRouter touch;
    private final CaptureExclusionController capture;
    private final boolean demo;
    private final IntConsumer listener;
    private int width, height;
    private long last;
    private boolean ready;
    private volatile int state = 0;
    private volatile float[] quickAreas = new float[0];
    private boolean quickGesture, quickMoved;
    private float quickStartX, quickStartY;

    MenuSurface(Context context, boolean demo, IntConsumer listener) {
        super(context);
        NativeBridge.ensureLoaded();
        this.demo = demo;
        this.listener = listener;
        touch = new TouchRouter(this);
        capture = new CaptureExclusionController(this, (status, error) -> {
            if (error != null) {
                android.util.Log.w("SamsaraCapture", "Capture exclusion " + status, error);
                android.widget.Toast.makeText(getContext(),
                        ((state & 1) != 0 ? "防录屏设置失败：" : "Capture exclusion unavailable: ")
                                + error.getClass().getSimpleName(), android.widget.Toast.LENGTH_LONG).show();
            } else android.util.Log.i("SamsaraCapture", "Capture exclusion " + status);
            listener.accept(state);
        });
        setEGLContextClientVersion(3);
        setEGLConfigChooser(8, 8, 8, 8, 0, 0);
        if (!demo) {
            setZOrderOnTop(true);
            getHolder().setFormat(PixelFormat.TRANSLUCENT);
        }
        setPreserveEGLContextOnPause(true);
        setRenderer(this);
    }
    @Override
    public void onSurfaceCreated(GL10 gl, EGLConfig config) {
        File data = new File(getContext().getFilesDir(), "samsara-ui-v3");
        ready = (data.isDirectory() || data.mkdirs()) &&
                NativeBridge.create(getContext().getAssets(), data.getAbsolutePath(), demo);
        if (ready && !demo) NativeBridge.command(14);
        if (!ready)
            post(() -> listener.accept(-1));
        last = System.nanoTime();
    }
    @Override
    public void onSurfaceChanged(GL10 gl, int width, int height) {
        this.width = width;
        this.height = height;
    }
    @Override
    public void onDrawFrame(GL10 gl) {
        if (!ready)
            return;
        long now = System.nanoTime();
        int flags = NativeBridge.frame(width, height, (now - last) * 1e-9f, getResources().getDisplayMetrics().density);
        last = now;
        quickAreas = NativeBridge.quickRegions();
        if (flags != state) {
            state = flags;
            post(() -> {
                capture.request((flags & 64) != 0);
                listener.accept(flags);
            });
        }
    }
    String captureStatus() { return capture.status(); }
    @Override protected void onAttachedToWindow() {
        super.onAttachedToWindow();
        capture.start();
    }
    @Override protected void onDetachedFromWindow() {
        capture.stop();
        super.onDetachedFromWindow();
    }
    void command(int id) { queueEvent(() -> NativeBridge.command(id)); }
    void search(String text) { queueEvent(() -> NativeBridge.search(text)); }
    void pointer(int action, float x, float y, float amount) {
        queueEvent(() -> NativeBridge.pointer(action, x, y, amount));
    }
    boolean editing() { return (state & 4) != 0; }
    boolean isTitle(float x, float y) {
        float s = Math.min(getWidth() / 852f, getHeight() / 432f);
        switch ((state >> 3) & 3) {
        case 0:
            return y >= getHeight() * .112f && y < getHeight() * .112f + 21 * s;
        case 1:
            return y < getHeight() * .5f - 159 * s;
        default:
            return y < getHeight() * .06f;
        }
    }
    boolean visibleMenu() { return (state & 6) != 0; }
    @Override
    public boolean onTouchEvent(MotionEvent e) {
        int action = e.getActionMasked();
        if (action == MotionEvent.ACTION_DOWN) {
            quickGesture = quickMoved = false;
            float[] areas = quickAreas;
            for (int i = 0; i + 3 < areas.length; i += 4) {
                if (e.getX() >= areas[i] && e.getX() < areas[i] + areas[i + 2]
                        && e.getY() >= areas[i + 1] && e.getY() < areas[i + 1] + areas[i + 3]) {
                    quickGesture = true;
                    quickStartX = e.getX(); quickStartY = e.getY();
                    float startX = quickStartX, startY = quickStartY;
                    queueEvent(() -> NativeBridge.quickTouch(0, startX, startY, 0, 0));
                    break;
                }
            }
        }
        if (quickGesture) {
            float dx = e.getX() - quickStartX, dy = e.getY() - quickStartY;
            int slop = android.view.ViewConfiguration.get(getContext()).getScaledTouchSlop();
            if (action == MotionEvent.ACTION_MOVE && (quickMoved || Math.hypot(dx, dy) > slop)) {
                quickMoved = true;
                queueEvent(() -> NativeBridge.quickTouch(1, 0, 0, dx, dy));
            } else if (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL) {
                int command = action == MotionEvent.ACTION_UP ? 2 : 3;
                queueEvent(() -> NativeBridge.quickTouch(command, 0, 0, dx, dy));
                quickGesture = false;
            }
            return true;
        }
        if (!visibleMenu() && !demo) return false;
        return touch.accept(e);
    }
    @Override
    public boolean onGenericMotionEvent(MotionEvent e) {
        if (!visibleMenu() && !demo) return false;
        if (e.getAction() != MotionEvent.ACTION_SCROLL)
            return super.onGenericMotionEvent(e);
        pointer(4, e.getX(), e.getY(), e.getAxisValue(MotionEvent.AXIS_VSCROLL));
        return true;
    }
}










