package dev.samsara.lsp;
import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
public final class ModuleActivity extends Activity {
    @Override protected void onCreate(Bundle saved) {
        super.onCreate(saved);
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        int pad = (int) (24 * getResources().getDisplayMetrics().density);
        panel.setPadding(pad, pad, pad, pad);
        TextView info = new TextView(this);
        info.setTextSize(18);
        info.setText("Samsara LSP 3.6\n\n新版 libxposed 模块 · API 101+ / target 102\n包名：dev.samsara.lsp\n作用域：com.miHoYo.Yuanshen\n\n在 LSP 管理器中启用本模块，并勾选目标应用，然后完全结束并重启目标应用。\n\n音量加：显示菜单，同时正常增大音量\n音量减：隐藏菜单，同时正常减小音量\n长按保持正常调音量，菜单仅响应首次按下\n\n菜单默认隐藏，HUD 按各自开关持续显示。音量键只控制菜单。冷启动默认 Opai，默认语言 English。语言选项在杂项 / 其他的界面设置中。\n\n三套界面通过「杂项 / 其他 → 界面设置」内的界面风格选择；长按界面设置打开详情，界面缩放可调整大小。\n\n功能状态、设置和位置全部自动保存，无需手动保存。长按功能，在设置末尾启用「快速开关」，收起主菜单后点击快捷开关控制功能，拖动调整位置。\n\n界面设置中可启用「防录屏」，尝试仅排除模块的渲染图层；隐藏接口不保证所有系统或录屏器支持，失败会提示。\n\n下面的本地预览不代表游戏注入成功。此页面也不把模块已安装当成框架已激活。\n");
        panel.addView(info);
        Button preview = new Button(this);
        preview.setText("打开本地预览");
        preview.setOnClickListener(v -> startActivity(new Intent(this, PreviewActivity.class)));
        panel.addView(preview);
        setContentView(panel);
        if (getIntent().getBooleanExtra("preview", false))
            startActivity(new Intent(this, PreviewActivity.class));
    }
}








