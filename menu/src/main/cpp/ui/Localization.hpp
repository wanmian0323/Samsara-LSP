#pragma once
bool chinese = false;
bool loadLanguage(const filesystem::path& file) {
    S value;
    ifstream(file) >> value;
    return value == "zh-CN";
}
bool saveLanguage(const filesystem::path& file, bool zh) {
    ofstream out(file);
    out << (zh ? "zh-CN" : "en");
    out.close();
    return !out.fail();
}
ImFont* zhFace = nullptr;
S localeKey(const S& s) {
    S k;
    for (unsigned char c : s)
        if (c != ' ')
            k += char(tolower(c));
    return k;
}
const map<S, S> translations = []() {
    map<S, S> result;
    istringstream lines(R"DICT(Combat=战斗
Movement=移动
Player=玩家
Visual=视觉
Visuals=视觉
Misc=杂项
Miscellaneous=杂项
Other=其他
Functions=功能
Configs=配置
Configurations=配置管理
Targets=目标
HUD Editor=界面编辑器
Search=搜索
Press CTRL+F to search within GUI=按 Ctrl+F 搜索模块
No modules found=未找到模块
Saved configurations=已保存的配置
Screen Shortcut=快速开关
Save=保存
Load=加载
Empty preset=空预设
Enabled=启用
Press a key=请按键
GLOBAL=全局
None=无
Style=界面风格
UI Scale=界面缩放
Auto Save=自动保存
Interface=渲染风格
LiquidGlass=液态玻璃
Modern=现代
Classic=经典
Target Mode=目标样式
Show Armor=显示护甲
Theme Color=主题色
Outline=描边
Show Win or Loss=显示胜负
Health Animation=血量动画
Lowercase=小写字母
Show suffix=显示后缀
Background=背景
Shadow=阴影
Right line=右侧边线
Self=自己
Players=玩家
Hostile=敌对生物
Angerable=可激怒生物
Water Creature=水生生物
Passive=被动生物
Invisible=隐身
Dead=已死亡
Sleeping=睡眠中
Friends=好友
singleplayer=单人游戏
Drag widgets and tap Done=拖动组件调整位置，点完成返回
Breaking Stone=正在破坏石头
Scaffold Toggled=自动搭路已切换
AimAssist=瞄准辅助
AirPush=空中推力
Allow KillAura=允许杀戮光环
Always=始终
Ambience=环境
Animations=动画
AntiBot=过滤机器人
AntiFire=隐藏火焰
AntiSwim=禁止游泳
Apply HUD shader=界面着色器
Armor Difference=护甲差值
ArrayList=模块列表
ArrayList mode=列表样式
Attack Cooldown=攻击冷却
Attack Counts=攻击次数
Attack Delay=攻击延迟
Attack Delay2=攻击延迟二
Attack Fireballs=攻击火球
Attack Teammates=攻击队友
Auto Armor=自动穿甲
Auto Close=自动关闭
AutoBlock=自动格挡
AutoBlock RMB=右键格挡
AutoClicker=自动连点
AutoHead=自动吃头
AutoRod=自动甩杆
AutoTool=自动工具
AutoWalk=自动行走
Backtrack=回溯
Backward=后退
Bar mode=边条位置
BedAura=自动拆床
BedPlates=床位标识
Blink=闪现
Blink Ticks=闪现刻数
Block=格挡
Block Y=方块高度
Blocks Only=仅方块
Break Blocks=破坏方块
Break Delay=破坏延迟
Cancel Hit Sound=关闭命中音效
Cape=披风
Cat=猫
Chance=概率
Check Durability=检查耐久度
Cherry=樱桃
ChestStealer=自动取物
ClickGui=界面设置
Close=关闭
Conditional=条件触发
Criticals=暴击
Cycle=循环
Default=默认
Delay=延迟
Delay Max=最大延迟
Delay Mode Jump Reset=延迟模式跳跃重置
Delay Mode Ticks=延迟模式刻数
Delay Range=延迟范围
Delay Ticks=延迟刻数
Delay Until Ground=延迟至落地
Disabled=已禁用
Disabler=禁用器
Distance=距离
Drop Food=丢弃食物
Drop Items=丢弃物品
Drop Tools=丢弃工具
Drop Trash=丢弃杂物
Dynamic Island=灵动岛
Eagle=边缘潜行
Edge Distance Max=最大边缘距离
Edge Distance Min=最小边缘距离
Emerald=翡翠
Fake Block=模拟格挡
Fake Player=模拟玩家
Fast Mode=快速模式
FastMine=快速挖掘
FastPlace=快速放置
Fireball=火球
Fireball Delay=火球延迟
Fireball2=火球二
FirstTick=第一刻
Flight=飞行
Floating Text=悬浮文字
Flower=花朵
Force Sprinting=强制疾跑
FullBright=全亮
Gold=金色
Ground=地面
HUD=游戏界面
Head=头部
Health=生命值
Health bar=血条
HitVec=命中向量
Hits Until Jump Max=跳跃前最大受击数
Hits Until Jump Min=跳跃前最小受击数
Horizontal=水平
Hypixel Chest=Hypixel 箱子
Ignore Shield=忽略盾牌
Index=索引
Inferno=烈焰
InvManager=背包管理
InvMove=背包移动
InventoryHUD=背包显示
Items=物品
Jump=跳跃
Jump By Delay=延迟跳跃
Jump By Received Hits=受击跳跃
Jump Reset=跳跃重置
Keep Y=保持高度
KeepAlive Packet=心跳包
KeepSprint=保持疾跑
KillAura=杀戮光环
Lag When Close=靠近时延迟
LagRange=延迟范围
Lavender=薰衣草紫
Left=左侧
Light Pink=浅粉色
LongJump=远跳
Max Arrows=最大箭数
Max Blocks=最大方块数
Max CPS=最高点击频率
Max Delay=最大延迟
Max Food=最大食物数
Max Projectiles=最大投掷物数
Min CPS=最低点击频率
Mode=模式
Motion=运动
MoveFix=移动修正
Name Check=名称检查
NameTags=名称标签
NoFall=无摔落伤害
NoGround=离地
NoHurtCam=关闭受伤抖动
NoJumpDelay=无跳跃延迟
NoSlow=无减速
Normal=普通
Nova=新星
Ocean=海洋
Offset=偏移
On Full=装满时
Only S/S Rotate=仅 S/S 转向
Opai Color=Opai 配色
Open Delay=打开延迟
Optimal=最优
Original=原始
Packet=数据包
Pitch Max=最大俯仰角
Pitch Min=最小俯仰角
Player Armor=玩家护甲
PlayerESP=玩家透视
Potion Status=药水状态
Predict=预判
Pull On Out Of Range=超出范围时收杆
Pushy=推动
Quick Swaps=快速切换
Rainbow=彩虹
Random=随机
Randomize=随机化
Range=范围
Raycast=射线检测
Raycast2=射线检测二
Reduce=降低
Reduce Motion=降低移动速度
Reduce Ticks=减少刻数
Release Delay=释放延迟
Remove Delay=移除延迟
Require Sword=需要持剑
Reset Delay=重置延迟
Reverse=反向
Right=右侧
Rotate=转向
Rotate to Entity=转向实体
Rotation Range=转向范围
Rotation Speed=转向速度
Rotations=转向
Sakura=樱花
Scaffold=自动搭路
Scale=缩放
Scoreboard=计分板
SecondTick=第二刻
Selection Mode=选择模式
SessionHUD=对局统计
Show Progress=显示进度
Silent=静默
Skip Trash=跳过杂物
Sky=天空
Slow Move=缓慢移动
Slow Move Tick=慢速移动刻数
Slow Release=缓慢释放
Sneak=潜行
Sneak Delay=潜行延迟
Speed=速度
Sprint=疾跑
Sprint Packet=疾跑数据包
Sprint Ticks=疾跑刻数
SprintReset=疾跑重置
Stasis=静止
Strict=严格
Surrounding=周围
Swap=切换
Swap Back=切回
Swap2=切换二
Swing Hand=挥手
Swing Scale=挥手幅度
Target Rendering=目标渲染
TargetHUD=目标信息
Telly RMB=右键 Telly
Theme=主题
Tick=游戏刻
Ticks=刻数
Ticks Until Jump Max=跳跃前最大刻数
Ticks Until Jump Min=跳跃前最小刻数
Time=时间
Timer=计时器
TriggerBot=自动触发
Universal=通用
Use PrevYaw=使用上次偏航角
Vanilla=原版
Velocity=击退调节
Vertical=垂直
Wait=等待
Wall Range=隔墙范围
Watchdog InvMove=Watchdog 背包移动
Watchdog Mode=Watchdog 模式
Watchdog Tower=Watchdog 塔搭
Whitelist=白名单
WindCharge=风弹
)DICT");
    S row;
    while (getline(lines, row)) {
        auto sep = row.find('=');
        if (sep != S::npos)
            result[localeKey(row.substr(0, sep))] = row.substr(sep + 1);
    }
    return result;
}();
S translated(const S& s) {
    if (!chinese || s.empty() || static_cast<unsigned char>(s.front()) >= 224)
        return s;
    auto it = translations.find(localeKey(s));
    if (it != translations.end())
        return it->second;
    for (const auto& p : initializer_list<pair<string_view, string_view>>{{"Preset ", "预设 "},
                                                                          {"Saved preset ", "已保存预设 "},
                                                                          {"Loaded preset ", "已加载预设 "},
                                                                          {"Time elapsed ", "已用时间 "},
                                                                          {"Break Progress: ", "破坏进度 "},
                                                                          {"HP: ", "生命值 "}})
        if (s.rfind(p.first, 0) == 0)
            return S(p.second) + s.substr(p.first.size());
    for (const auto& p : initializer_list<pair<string_view, string_view>>{{" enabled", " 已启用"},
                                                                          {" disabled", " 已关闭"},
                                                                          {"   (off)", "（已关闭）"},
                                                                          {" blocks", " 个方块"},
                                                                          {" kills", " 次击杀"},
                                                                          {" wins", " 次胜利"}})
        if (s.size() > p.first.size() && s.compare(s.size() - p.first.size(), p.first.size(), p.first) == 0)
            return translated(s.substr(0, s.size() - p.first.size())) + S(p.second);
    return s;
}
ImFont* textFace(const S& s) {
    return any_of(s.begin(), s.end(), [](unsigned char c) { return c >= 0xe0; }) ? zhFace : font;
}


