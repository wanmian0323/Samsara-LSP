#include <jni.h>
#include <android/asset_manager_jni.h>
#include <android/log.h>
#include <android/bitmap.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include "imgui.h"
#include "imgui_impl_opengl3.h"

static ImFont* font;
static constexpr float PI = 3.14159265359f;
static ImVec2 V(float x, float y) {
    return {x, y};
}
static bool demoScene = true;
#include "../ui/MenuRenderer.hpp"

#define JNI_FN extern "C" JNIEXPORT
#define BRIDGE(name) JNICALL Java_dev_samsara_menu_NativeBridge_##name
static bool ready = false;
static bool initialized = false;

JNI_FN jboolean BRIDGE(create)(JNIEnv* env, jclass, jobject assets, jstring path, jboolean demo) {
    ready = false;
    if (ImGui::GetCurrentContext()) {
        // GLSurfaceView invokes this callback again after context loss.
        if (ImGui::GetIO().BackendRendererUserData)
            ImGui_ImplOpenGL3_Shutdown();
        ImGui::DestroyContext();
    }
    blur = Backdrop{};
    zhFace = nullptr;
    demoScene = demo;
    const char* raw = env->GetStringUTFChars(path, nullptr);
    root = raw;
    env->ReleaseStringUTFChars(path, raw);
    auto mgr = AAssetManager_fromJava(env, assets);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    if (!mgr || !loadFonts(mgr) || !loadSprites(mgr) || !ImGui_ImplOpenGL3_Init("#version 300 es")) {
        __android_log_print(ANDROID_LOG_ERROR, "Samsara", "Unable to load fonts, textures or GLES backend");
        return JNI_FALSE;
    }
    if (!initialized) {
        init();
        initialized = true;
        chinese = false; // English is the default; the Language setting restores explicit choices.
    } else {
        drag = -1;
        moving = nullptr;
        binding = nullptr;
        resetWindows();
        popup = nullptr;
        configs = false;
        listOpen = nullptr;
        notices.clear();
        animated.clear();

    }
    resetUiContextClock();
    configurationDirty = true;
    ready = true;
    return JNI_TRUE;
}

JNI_FN jint BRIDGE(frame)(JNIEnv*, jclass, jint width, jint height, jfloat seconds, jfloat density) {
    if (!ready || width < 2 || height < 2)
        return 0;
    auto& io = ImGui::GetIO();
    screenDensity = isfinite(density) && density > 0 ? density : 1;
    io.DisplaySize = V(width, height);
    io.DeltaTime = clamp(seconds, .001f, .08f);
    glViewport(0, 0, width, height);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();
    render();
    autosaveConfiguration();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return (chinese ? 1 : 0) | (menu ? 2 : 0) | (edit ? 4 : 0) | (style() << 3) |
           ((focusSearch && menu) ? 32 : 0) | (captureExcluded() ? 64 : 0);
}

JNI_FN void BRIDGE(pointer)(JNIEnv*, jclass, jint action, jfloat x, jfloat y, jfloat amount) {
    if (!ready)
        return;
    configurationDirty = true;
    auto& io = ImGui::GetIO();
    io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
    io.AddMousePosEvent(x, y);
    switch (action) {
    case 0:
        io.AddMouseButtonEvent(0, true);
        break;
    case 1:
        io.AddMouseButtonEvent(0, false);
        break;
    case 2:
        break;
    case 3:
        io.AddMouseButtonEvent(1, true);
        io.AddMouseButtonEvent(1, false);
        break;
    case 4:
        io.AddMouseWheelEvent(0, amount);
        break;
    }
}
JNI_FN void BRIDGE(command)(JNIEnv*, jclass, jint cmd) {
    if (!ready || (start < 0 && cmd != 13 && cmd != 14 && cmd != 15))
        return;
    configurationDirty = true;
    switch (cmd) {
    case 0:
    case 1:
    case 2:
        switchTo(cmd);
        break;
    case 3:
        focusSearch = false;
        if (edit) {
            edit = false;
            change(true);
        } else
            change(!menu);
        break;
    case 4:
        focusSearch = false;
        edit = !edit;
        change(!edit);
        break;
    case 5:
        gui->items[2].v = !gui->items[2].v;
        break;
    case 6:
        if (edit) {
            edit = false;
            change(true);
        } else if (listOpen)
            listOpen = nullptr;
        else if (popup || configs) {
            for (auto& w : windows)
                w.visible = false;
            popup = nullptr;
            configs = false;
        } else if (menu)
            change(false);
        break;
    case 7:
        if (start >= 0)
            save(0);
        saveConfiguration();
        break;
    case 8:
        focusSearch = false;
        break;
    case 9:
        hud->items[8].v = !hud->items[8].v;
        break;
    case 10:
        hud->items[6].v = !hud->items[6].v;
        break;
    case 11:
        message("Breaking Stone", 2);
        break;
    case 13:
        setMenuVisible(!menu && !edit);
        break;
    case 14:
        setMenuVisible(false);
        break;
    case 15:
        if (!menu || edit) setMenuVisible(true);
        break;
    case 12:
        message("Scaffold Toggled", 1);
        break;
    }
}
JNI_FN void BRIDGE(search)(JNIEnv* env, jclass, jstring text) {
    if (!ready)
        return;
    auto raw = env->GetStringUTFChars(text, nullptr);
    query = raw;
    ndest = 0;
    nscroll = 0;
    page = 0;
    env->ReleaseStringUTFChars(text, raw);
}





JNI_FN jfloatArray BRIDGE(quickRegions)(JNIEnv* env, jclass) {
    auto array = env->NewFloatArray(int(quickRegions.size() * 4));
    vector<float> values;
    for (const auto& region : quickRegions) {
        values.push_back(region.x); values.push_back(region.y);
        values.push_back(region.w); values.push_back(region.h);
    }
    if (!values.empty()) env->SetFloatArrayRegion(array, 0, int(values.size()), values.data());
    return array;
}
JNI_FN void BRIDGE(quickTouch)(JNIEnv*, jclass, jint action, jfloat x, jfloat y, jfloat dx, jfloat dy) {
    if (ready) quickTouch(action, x, y, dx, dy);
}




