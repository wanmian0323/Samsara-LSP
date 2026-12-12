package dev.samsara.demo;

import android.app.Activity;
import android.graphics.Color;
import android.os.Bundle;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.window.OnBackInvokedDispatcher;
import android.widget.FrameLayout;
import android.widget.TextView;
import dev.samsara.menu.SamsaraSlot;

public final class MainActivity extends Activity {
    private SamsaraSlot slot;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        FrameLayout host = new FrameLayout(this);
        host.setBackgroundColor(0xff22273b);
        if (!BuildConfig.STANDALONE) {
            TextView tag = new TextView(this);
            tag.setText("SAMSARA  /  TEST HOST");
            tag.setTextColor(0xff687696);
            tag.setTextSize(28);
            tag.setGravity(android.view.Gravity.CENTER);
            host.addView(tag);
        }
        slot = BuildConfig.STANDALONE && getIntent().getBooleanExtra("injectedPreview", false)
            ? SamsaraSlot.injected(this) : new SamsaraSlot(this, BuildConfig.STANDALONE);
        host.addView(slot);
        setContentView(host);
        host.setOnApplyWindowInsetsListener((view, insets) -> {
            android.graphics.Insets bars = insets.getInsets(WindowInsets.Type.displayCutout());
            view.setPadding(bars.left, bars.top, bars.right, bars.bottom);
            return insets;
        });
        if (android.os.Build.VERSION.SDK_INT >= 33) {
            getOnBackInvokedDispatcher().registerOnBackInvokedCallback(
                OnBackInvokedDispatcher.PRIORITY_DEFAULT, this::back);
        }
    }
    @Override
    public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) {
            WindowInsetsController ui = getWindow().getInsetsController();
            if (ui != null) {
                ui.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                ui.hide(WindowInsets.Type.systemBars());
            }
        }
    }
    private void back() {
        if (!slot.closeMenu())
            finish();
    }
    @Override
    public void onBackPressed() {
        back();
    }
    @Override
    protected void onPause() {
        slot.pause();
        super.onPause();
    }
    @Override
    protected void onResume() {
        super.onResume();
        slot.resume();
    }
}

