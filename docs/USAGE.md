# Samsara LSP 3.6

新版 libxposed 模块，作用域与主进程均为 com.miHoYo.Yuanshen。包名 dev.samsara.lsp，versionCode 9。minSdk 30，适配目标 Android 11–17；未完成所有系统、ROM、框架组合实测。minApiVersion 101、targetApiVersion 102。arm64-v8a / x86_64，GLES3。交付 APK 为调试签名测试包。

## 安装

覆盖安装 Samsara-LSP-3.6.apk，在 LSP 中启用 Samsara LSP，作用域勾选目标应用，完全结束并重启目标应用。模块桌面信息页提供本地预览；本地预览不等同游戏注入测试。

## 菜单与 HUD

音量加展开菜单，音量减收起菜单，两个键继续正常调节音量。长按不反复触发菜单开关。保留开、关动画。HUD 按各自开关持续显示，不随音量减关闭；编辑 HUD 时按音量减退出编辑。

## 风格与大小

没有独立的底部风格选择条，也没有顶部工具栏。

- Opai：在「杂项」里长按「界面设置」，展开详情。
- Modern：在「其他 / Other」找到「界面设置」，长按打开设置窗口。
- Neverlose：进入「杂项 / Misc」，找到「界面设置」项目；如已折叠，点标题展开。
- 在上述设置中，「界面风格」选择 Opai / Modern / Neverlose，「界面缩放」调节菜单大小（0.5–1.5，放大受屏幕可用空间限制）。

默认缩放同时参考屏幕像素、窗口尺寸及屏幕密度。手机和平板按各自屏幕适配；游戏横屏和测试软件竖屏的可用空间不同，可使用设置中的缩放进一步调整。改变布局尺寸后，UI 会限制在可见范围。

## 自动保存

没有手动保存按钮。功能开启/关闭、设置、界面风格和缩放、Opai 面板位置、Modern / Neverlose 主窗口位置、HUD 位置及快捷开关的位置自动保存。

修改后短间隔检查保存，切到后台时再次保存；快捷开关点击、拖动结束时立即保存。未发生操作时不持续写入。配置先写临时文件，再原子替换正式文件；键使用稳定功能/设置名称。老版本布局数据按兼容格式导入。

配置位于当前宿主私有 files/samsara-ui-v3/configuration-v1.txt，内部格式版本为 2。测试软件与游戏各自使用各自的私有配置。卸载或清除宿主数据会移除配置。

## 快速开关

长按任一功能打开其设置，在末尾启用「快速开关」。收起主菜单且关闭动画结束后，对应功能的小开关出现在屏幕上：

- 点击切换对应功能，不展开主菜单。
- 拖动调整位置，拖动不会同时切换功能。
- 开启或关闭状态用当前主题的颜色和滑块显示，样式随 Opai / Modern / Neverlose 改变。
- 大小约 72dp × 26dp，不随主菜单缩放一起变大；文字超出紧凑区域时裁切。
- 位置以 dp 保存，调整主菜单缩放不会改变快捷开关的屏幕位置。
- 主菜单展开时隐藏快捷开关，避免与菜单输入冲突；禁用该功能的「快速开关」后移除。
- 仅快捷开关区域接收它的点击/拖动；其它屏幕区域继续接收宿主触摸。

菜单开关保留原项目演示逻辑，没有接入游戏内部功能。

## 构建

JDK 17、SDK 36、NDK 27.0.12077973、CMake 3.22.1，设置 ANDROID_HOME：

    .\gradlew.bat :lsp:assembleDebug :lsp:lintDebug
    cmake -S tests -B build/check -G "MinGW Makefiles"
    cmake --build build/check -j 4
    ctest --test-dir build/check --output-on-failure

APK 输出在 lsp/build/outputs/apk/debug。源码不包含本地 SDK、缓存或签名私钥。模块框架入口为 META-INF/xposed/java_init.list；框架日志关键字 Samsara。保留 3.1 的上下文时钟/字体断言修复和 3.2 的 HUD 与菜单动画分离。

libxposed 官方参考：https://github.com/libxposed/example ，https://libxposed.github.io/api/io/github/libxposed/api/package-summary.html 。许可见 LICENSE 与各第三方目录。

## 3.5 实验性防录屏

界面设置新增默认关闭的防录屏开关，自动保存。具体作用范围、失败提示和设备验收步骤见 [防录屏对接说明](CAPTURE.md)。新增字形已补入中文字体子集；需要重建该子集时使用 tests/UpdateCaptureFont.py，输入 Google Fonts 官方 Noto Sans SC 可变字体。

## 3.6 语言、启动与字体

- 语言选项已移入杂项/其他 → Interface Settings（界面设置）→ Language，提供 English / 中文，默认 English；显式选择后的语言随配置保存。原三个页面上的独立语言按钮已移除。
- 每次进程冷启动从 Opai 开始；其它功能状态、设置和位置仍恢复。运行中可继续切换 Modern / Neverlose。
- 字体源文件位于 menu/src/main/fonts，CMake 使用 EmbeddedFonts.cmake 将原始字节编入各 ABI 原生库的只读段。APK 不含独立 .ttf/.otf/.ttc/.woff 文件，也不向共享存储导出字体。
- APK 中保留 assets/licenses 下的字体许可文本。源码包保留原始字体，供可复现构建使用；字体不是加密或不可提取的数据。
- samsara-v33.xml 等旧文件来自之前 ADB 的界面转储，不是模块运行时生成的文件。新版不写共享存储 XML，配置仍存宿主应用私有目录。
