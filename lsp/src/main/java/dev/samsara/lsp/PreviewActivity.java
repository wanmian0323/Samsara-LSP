package dev.samsara.lsp;
import android.app.Activity;
import android.os.Bundle;
import android.util.Log;
import android.widget.TextView;
import dev.samsara.menu.OverlayController;
public final class PreviewActivity extends Activity {
    private OverlayController controller;
    private int taps;
    @Override protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        setVolumeControlStream(android.media.AudioManager.STREAM_MUSIC);
        TextView host = new TextView(this);
        host.setTextSize(22);
        host.setGravity(android.view.Gravity.CENTER);
        host.setText("本地挂载预览 · 音量加显示 / 音量减隐藏\n点击这里测试隐藏时触摸透传：0");
        host.setOnClickListener(v -> host.setText("本地挂载预览 · 音量加显示 / 音量减隐藏\n点击这里测试隐藏时触摸透传：" + ++taps));
        setContentView(host);
        controller = new OverlayController(getApplicationInfo(), (message, error) -> {
            if (error == null) Log.i("Samsara", message);
            else Log.e("Samsara", message, error);
        });
        registerActivityLifecycleCallbacks(controller);
    }
    @Override protected void onDestroy() {
        super.onDestroy();
        unregisterActivityLifecycleCallbacks(controller);
    }
}


