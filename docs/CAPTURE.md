# 防录屏对接

3.5 在「杂项 / 其他 → 界面设置」中加入默认关闭的「防录屏」开关，沿用自动配置保存。

## 对接方式

- JNI 帧状态的 bit 64 传递 Exclude From Capture 设置；GL 线程只读取设置，SurfaceControl 操作在主线程执行。
- 仅操作模块 MenuSurface 的 SurfaceControl，不修改宿主窗口、不设置 FLAG_SECURE，不读取或写入第三方 ELF 地址。
- 通过反射调用 SurfaceControl.Transaction.setSkipScreenshot，提交并关闭事务。该方法为隐藏接口。
- 约每 100 ms 核对当前图层；开关变化或 Surface 创建/变化时立即检查。不同图层会重新提交，失败不更新成功缓存；错误重试间隔 2 秒，同一错误只提示一次。
- 关闭开关时清除此前提交的标记；视图移除时停止检查并尝试恢复标记。Surface 重建不会丢掉待清除状态。
- 失败会提示并写入 SamsaraCapture 日志，不中断原有 UI，不自动改成整窗 FLAG_SECURE。

附带 ZIP 中的反编译资料只用作行为参考，没有执行其中脚本，没有把原始反编译文件、class 或旧地址加入模块。新增控制器独立实现，并处理图层重建与生命周期。

## 范围和限制

本实现作用于菜单/HUD/快捷开关共用的原生渲染 Surface。宿主画面、Java 搜索对话框或其他窗口不在此标记范围。

「transaction submitted」只表示调用及事务提交未抛异常，不等于已证明截图/录屏排除成功。隐藏 API、系统权限、ROM 合成器和不同录屏方式可能使其不可用或效果不同；不保证所有 Android 11–17 设备支持。启动及图层切换期间也不承诺零帧间隙。

本轮没有连接 ADB 设备，尚未实测系统截图、录屏或游戏环境效果。独立预览未必具备 LSPosed 环境允许的隐藏接口访问能力；需分别测试。

## 验收

1. 更新 APK 后完全结束并重启宿主；先确认防录屏关闭时可以正常截图。
2. 打开开关，查看是否有失败提示及 SamsaraCapture 日志。
3. 分别测试系统截图和系统录屏，确认屏幕仍显示模块 UI、捕获内容是否排除它，同时确认宿主画面正常。
4. 关闭开关后确认截图/录屏恢复包含模块 UI。
5. 测试切后台、返回前台、旋转和重建页面，以及开启状态下重启后的恢复。
6. 记录系统/API、框架、ROM、录屏方式、失败信息。不要仅凭设置开关或 submitted 日志判断有效。

公开参考：
- AOSP SurfaceControl.setSkipScreenshot：https://android.googlesource.com/platform/frameworks/base/+/9c748b5c58dfccad22593c042cb5e5794b0e0984/core/java/android/view/SurfaceControl.java
- SurfaceView 安全表面接口（与此实现不同）：https://developer.android.com/reference/android/view/SurfaceView#setSecure(boolean)
