add(0, "AimAssist", false, {num("Range", 6.0, 3.0, 8.0, 0.5), num("Speed", 5.0, 1.0, 10.0, 0.5)});
add(0, "AntiBot", false, {});
add(0, "AutoClicker", false,
    {num("Min CPS", 8.0, 1.0, 20.0, 1.0), num("Max CPS", 12.0, 1.0, 20.0, 1.0), flag("Randomize", true),
     flag("Break Blocks", false)});
add(0, "AutoRod", false, {flag("Pull On Out Of Range", true), flag("Target Rendering", true)});
add(0, "Criticals", false, {mode("Mode", {"Packet", "Timer"})});
add(0, "KillAura", false,
    {mode("Rotations", {"Head", "Optimal"}),
     mode("AutoBlock", {"None", "Vanilla", "Watchdog", "Watchdog2", "Swap", "Swap2", "Cycle"}),
     flag("Predict", false), num("Attack Delay", 3.0, 0.0, 10.0, 1.0),
     num("Attack Delay2", 3.0, 0.0, 10.0, 1.0), num("Rotation Range", 5.0, 3.0, 10.0, 0.5),
     num("Wall Range", 0.0, 0.0, 3.0, 0.1), flag("Attack Cooldown", true), flag("Ignore Shield", false),
     flag("Require Sword", false), flag("AutoBlock RMB", false), flag("Attack Teammates", true),
     flag("Attack Fireballs", false)});
add(0, "SprintReset", false,
    {num("Release Delay", 2.0, 1.0, 5.0, 1.0), num("Reset Delay", 0.0, 0.0, 10.0, 1.0),
     mode("Mode", {"WTap", "STap"})});
add(0, "TriggerBot", false, {});
add(0, "Velocity", false,
    {mode("Mode", {"Original", "Reduce", "Delay", "JumpReset"}),
     num("Chance", 100.0, 0.0, 100.0, 1.0),
     flag("Jump By Received Hits", false),
     num("Hits Until Jump Min", 2.0, 0.0, 10.0, 1.0),
     num("Hits Until Jump Max", 2.0, 0.0, 10.0, 1.0),
     flag("Jump By Delay", true),
     num("Ticks Until Jump Min", 2.0, 0.0, 20.0, 1.0),
     num("Ticks Until Jump Max", 2.0, 0.0, 20.0, 1.0),
     num("Horizontal", 100.0, 0.0, 100.0, 5.0),
     num("Vertical", 100.0, 0.0, 100.0, 5.0),
     num("Reduce Motion", 1.0, 0.0, 1.0, 0.1),
     num("Reduce Ticks", 0.0, 0.0, 5.0, 1.0),
     mode("Reduce", {"Disabled", "Normal", "AirPush"}),
     flag("Jump Reset", false),
     flag("Delay", false),
     num("Delay Ticks", 4.0, 1.0, 15.0, 1.0),
     num("Delay Range", 3.0, 1.0, 4.0, 0.5),
     flag("Delay Until Ground", false),
     flag("Reverse", false),
     num("Attack Counts", 1.0, 1.0, 5.0, 1.0),
     num("Sprint Ticks", 3.0, 1.0, 5.0, 1.0),
     num("Max Delay", 1000.0, 0.0, 1000.0, 50.0),
     flag("Swing Hand", false),
     num("Delay Mode Ticks", 3.0, 1.0, 5.0, 1.0),
     flag("Delay Mode Jump Reset", false)});
add(1, "AntiSwim", false, {});
add(1, "AutoWalk", false, {flag("Rotate to Entity", false)});
add(1, "Blink", false,
    {num("Tick", 30.0, 5.0, 200.0, 1.0), flag("Slow Release", true), flag("Slow Move", false),
     num("Slow Move Tick", 5.0, 2.0, 5.0, 1.0), flag("Fake Player", false)});
add(1, "Flight", false, {num("Speed", 1.0, 1.0, 10.0, 0.5)});
add(1, "InvMove", false, {num("Motion", 1.0, 0.1, 1.0, 0.1)});
add(1, "KeepSprint", true, {num("Speed", 0.6, 0.6, 1.0, 0.05)});
add(1, "LongJump", false,
    {mode("Mode", {"Fireball", "Fireball2"}), num("Fireball Delay", 200.0, 100.0, 1000.0, 50.0),
     flag("Show Progress", false)});
add(1, "MoveFix", false, {mode("Mode", {"Silent", "Strict"}), flag("Use PrevYaw", true)});
add(1, "NoSlow", false,
    {num("Speed", 0.2, 0.2, 1.0, 0.1), flag("Force Sprinting", false), flag("Rotate", false),
     flag("NoGround", false), mode("Swap", {"Disabled", "Always", "FirstTick", "SecondTick"}),
     mode("Block", {"Disabled", "Always", "FirstTick", "SecondTick"})});
add(1, "Speed", false, {flag("Rotate", false), flag("Jump", false)});
add(1, "Sprint", true, {});
add(1, "Stasis", false, {num("Delay", 15.0, 10.0, 50.0, 1.0)});
add(1, "Timer", false, {num("Speed", 1.0, 0.1, 5.0, 0.1)});
add(2, "AutoHead", false, {num("Health", 4.0, 1.0, 15.0, 1.0)});
add(2, "AutoTool", false, {flag("Swap Back", true)});
add(2, "Backtrack", false, {num("Range", 6.0, 4.0, 8.0, 0.5), num("Ticks", 2.0, 1.0, 10.0, 1.0)});
add(2, "BedAura", false,
    {num("Range", 5.0, 1.0, 8.0, 0.5), num("Speed", 1.0, 1.0, 2.0, 0.05),
     num("Break Delay", 2.0, 1.0, 4.0, 1.0), flag("Surrounding", false), flag("Allow KillAura", false),
     flag("Only S/S Rotate", false), flag("Watchdog Mode", false)});
add(2, "ChestStealer", false,
    {num("Delay", 2.0, 0.0, 20.0, 1.0), num("Delay Max", 2.0, 0.0, 20.0, 1.0),
     num("Open Delay", 1.0, 0.0, 20.0, 1.0), flag("Hypixel Chest", false), flag("Name Check", true),
     flag("Skip Trash", true), flag("Quick Swaps", true), flag("Auto Close", true),
     mode("Selection Mode", {"Index", "Distance", "Random"}),
     mode("On Full", {"Wait", "Close", "Drop Trash"})});
add(2, "Eagle", false,
    {num("Edge Distance Min", 0.4, 0.01, 1.3, 0.01), num("Edge Distance Max", 0.6, 0.01, 1.3, 0.01),
     flag("Conditional", true), num("Pitch Min", -90.0, -90.0, 90.0, 1.0),
     num("Pitch Max", 90.0, -90.0, 90.0, 1.0)});
add(2, "FastMine", false, {num("Speed", 1.5, 1.0, 5.0, 0.1), flag("Remove Delay", true)});
add(2, "FastPlace", false, {num("Delay", 1.0, 0.0, 3.0, 1.0), flag("Blocks Only", true)});
add(2, "InvManager", false,
    {num("Delay", 2.0, 0.0, 20.0, 1.0), num("Delay Max", 2.0, 0.0, 20.0, 1.0),
     num("Open Delay", 1.0, 0.0, 20.0, 1.0), flag("Auto Armor", true), flag("Check Durability", true),
     flag("Drop Tools", false), flag("Drop Food", false), flag("Drop Items", true),
     num("Max Blocks", 128.0, 0.0, 2304.0, 1.0), num("Max Projectiles", 64.0, 0.0, 2304.0, 1.0),
     num("Max Arrows", 256.0, 0.0, 2304.0, 1.0), num("Max Food", 64.0, 0.0, 2304.0, 1.0),
     flag("Hypixel", false)});
add(2, "LagRange", false,
    {num("Range", 6.0, 4.0, 8.0, 0.5), num("Blink Ticks", 5.0, 2.0, 10.0, 1.0),
     flag("Lag When Close", false)});
add(2, "NoFall", false, {mode("Mode", {"Universal", "Ground", "NoGround"})});
add(2, "NoJumpDelay", false, {});
add(2, "Scaffold", false,
    {mode("Rotations", {"HitVec", "Backward", "Offset", "Raycast", "Raycast2"}),
     num("Rotation Speed", 2.0, 0.0, 10.0, 0.5),
     mode("Fast Mode", {"Disabled", "Telly", "Watchdog", "Watchdog2", "Watchdog3"}),
     flag("Telly RMB", false), flag("Keep Y", false), flag("Watchdog Tower", false), flag("Sneak", false),
     num("Sneak Delay", 0.0, 0.0, 25.0, 1.0)});
add(3, "Ambience", false, {flag("Cancel Hit Sound", false), num("Time", 6000.0, 0.0, 24000.0, 100.0)});
add(3, "Animations", true,
    {flag("Fake Block", false), num("Block Y", 0.1, 0.05, 0.3, 0.05),
     num("Swing Scale", 0.9, 0.1, 1.0, 0.1), num("Scale", 1.0, 0.1, 2.0, 0.1),
     num("X", 0.0, -2.0, 2.0, 0.05), num("Y", 0.0, -2.0, 2.0, 0.05), num("Z", 0.0, -2.0, 2.0, 0.05)});
add(3, "AntiFire", false, {});
add(3, "BedPlates", false, {num("Range", 16.0, 8.0, 32.0, 1.0)});
add(3, "Cape", true, {mode("Cape", {"Cryptix", "Cat", "Pushy", "Sky"})});

add(3, "FullBright", true, {});
add(3, "HUD", true,
    {flag("Dynamic Island", true), flag("ArrayList", true), flag("Potion Status", true),
     flag("InventoryHUD", true), flag("TargetHUD", true), flag("SessionHUD", true),
     mode("ArrayList mode", {"Default", "Opai"}), mode("Bar mode", {"Left", "Right", "None"})});
add(3, "NameTags", false,
    {flag("Players", true), flag("Items", true), flag("Player Armor", true), flag("Armor Difference", true),
     flag("Floating Text", true), flag("Apply HUD shader", true), num("Scale", 6.0, 1.0, 2.0, 1.0)});
add(3, "NoHurtCam", true, {});
add(3, "PlayerESP", false, {flag("2D", false), flag("Health bar", false), flag("Outline", false)});
add(3, "Scoreboard", false, {num("X", 0.0, 0.0, 1000.0, 1.0), num("Y", 0.0, -500.0, 500.0, 1.0)});
add(3, "Theme", false,
    {mode("Theme", {"Default", "Cherry", "Emerald", "Flower", "Gold", "Inferno", "Nova", "Ocean", "Rainbow",
                    "Sakura"}),
     num("Speed", 1.0, 0.5, 5.0, 0.25)});
add(4, "ClickGui", false, {mode("Opai Color", {"Lavender", "Light Pink"})});
add(4, "Disabler", false,
    {flag("KeepAlive Packet", false), flag("Sprint Packet", false), flag("Watchdog InvMove", false)});
add(4, "Whitelist", false, {});
add(4, "WindCharge", false, {num("RotationSpeed", 5.0, 1.0, 10.0, 0.1), flag("Jump", true)});
