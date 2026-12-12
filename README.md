# Samsara LSP

Android LSPosed 菜单模块，提供 **Opai / Modern / Neverlose** 三套界面、独立 HUD、主题快捷开关与自动配置保存。

## 界面预览

早期演示截图，仅展示界面风格。

| Opai | Modern | Neverlose |
| :---: | :---: | :---: |
| [![Opai 界面](docs/opai.png)](docs/opai.png) | [![Modern 界面](docs/modern.png)](docs/modern.png) | [![Neverlose 界面](docs/neverlose.png)](docs/neverlose.png) |

## 使用

1. 从 [Releases](https://github.com/wanmian0323/Samsara-LSP/releases) 下载 APK，在 LSPosed 中启用，作用域选择 `com.miHoYo.Yuanshen`，重启目标应用。
2. **音量加打开菜单，音量减收起菜单**，正常调音量功能保留；HUD 独立显示。
3. 在「杂项 / 其他 → 界面设置」切换风格和调整缩放。长按功能可启用「快速开关」，收起菜单后点击控制、拖动定位。

功能状态、设置和位置自动保存。当前为 UI 演示，不包含游戏内部功能实现。适配目标 Android 11–17，已在 Android 16 平板验证；其余环境仍需测试。

## 构建

JDK 17、SDK 36、NDK 27.0.12077973、CMake 3.22.1：

```powershell
.\gradlew.bat :lsp:assembleDebug
```

详见 [使用与开发说明](docs/USAGE.md)。

## 许可

[GNU AGPLv3](LICENSE)。分发本项目及修改版须按协议提供相应源码；通过网络向用户提供修改版服务时也须按协议提供源码。私人使用不要求公开。

原始源码包随附的 GPLv3 代码保留原许可，文本见 [LICENSES/GPL-3.0.txt](LICENSES/GPL-3.0.txt)；与 AGPLv3 修改部分组合发布时适用 GPLv3 第 13 条。第三方组件保留各自许可，见 [NOTICE](NOTICE)。
