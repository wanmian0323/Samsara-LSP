#pragma once
#include <android/asset_manager.h>
#include <android/imagedecoder.h>
#include <GLES3/gl3.h>
#include <memory>

struct Sprite {
    GLuint view;
    int w, h;
};
static map<S, Sprite> sprites;
static ImFont *google, *regular, *bold, *product, *rock, *rockM, *rockB;
using Asset = unique_ptr<AAsset, decltype(&AAsset_close)>;

static ImFont* loadFont(AAssetManager* mgr, const S& name) {
    Asset a(AAssetManager_open(mgr, ("fonts/" + name + ".ttf").c_str(), AASSET_MODE_BUFFER), AAsset_close);
    if (!a)
        return nullptr;
    int size = AAsset_getLength(a.get());
    void* data = IM_ALLOC(size);
    if (AAsset_read(a.get(), data, size) != size) {
        IM_FREE(data);
        return nullptr;
    }
    return ImGui::GetIO().Fonts->AddFontFromMemoryTTF(data, size, 16);
}
static bool loadFonts(AAssetManager* mgr) {
    google = font = loadFont(mgr, "googlesans-medium");
    regular = loadFont(mgr, "googlesans-regular");
    bold = loadFont(mgr, "googlesans-bold");
    product = loadFont(mgr, "productsans-medium");
    rock = loadFont(mgr, "rockstar-regular");
    rockM = loadFont(mgr, "rockstar-medium");
    rockB = loadFont(mgr, "rockstar-bold");
    if (!font || !regular || !bold || !product || !rock || !rockM || !rockB)
        return false;
    zhFace = loadFont(mgr, "NotoSansSC-Regular");
    ImGui::GetIO().FontDefault = google;
    return zhFace != nullptr;
}
static bool decode(AAssetManager* mgr, const S& path) {
    Asset a(AAssetManager_open(mgr, path.c_str(), AASSET_MODE_BUFFER), AAsset_close);
    AImageDecoder* raw = nullptr;
    if (!a || AImageDecoder_createFromAAsset(a.get(), &raw) != ANDROID_IMAGE_DECODER_SUCCESS)
        return false;
    unique_ptr<AImageDecoder, decltype(&AImageDecoder_delete)> decoder(raw, AImageDecoder_delete);
    auto header = AImageDecoder_getHeaderInfo(raw);
    int w = AImageDecoderHeaderInfo_getWidth(header), h = AImageDecoderHeaderInfo_getHeight(header);
    AImageDecoder_setAndroidBitmapFormat(raw, ANDROID_BITMAP_FORMAT_RGBA_8888);
    AImageDecoder_setUnpremultipliedRequired(raw, true);
    vector<unsigned char> data(w * h * 4);
    if (AImageDecoder_decodeImage(raw, data.data(), w * 4, data.size()) != ANDROID_IMAGE_DECODER_SUCCESS)
        return false;
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    sprites[filesystem::path(path).stem().string()] = {tex, w, h};
    return true;
}
static bool loadSprites(AAssetManager* mgr) {
    sprites.clear();
    for (S folder : {"hud", "hud/potion"}) {
        unique_ptr<AAssetDir, decltype(&AAssetDir_close)> dir(AAssetManager_openDir(mgr, folder.c_str()),
                                                              AAssetDir_close);
        if (!dir)
            return false;
        while (auto n = AAssetDir_getNextFileName(dir.get())) {
            if (filesystem::path(n).extension() == ".png" && !decode(mgr, folder + "/" + n))
                return false;
        }
    }
    return sprites.size() == 24;
}
void imageUI(S id, float x, float y, float w, float h, C tint = 0xffffff, float opacity = 1, float u = 0,
             float v = 1) {
    auto& im = sprites.at(id);
    dl->AddImage((ImTextureID)im.view, pt(x, y), pt(x + w, y + h), V(u, 0), V(v, 1), color(tint, opacity));
}
void sliced(S id, float x, float y, float w, float h, float edge, float factor, C tint) {
    float l = edge / factor, t = edge / sprites.at(id).w;
    imageUI(id, x, y, l, h, tint, 1, 0, t);
    imageUI(id, x + l, y, w - 2 * l, h, tint, 1, t, 1 - t);
    imageUI(id, x + w - l, y, l, h, tint, 1, 1 - t, 1);
}
void potion(float x, float y, int n) {
    S effect = n ? "strength" : "speed";
    float w = (n ? 312 : 268) * .25f;
    C tint = n ? 0x932423 : 0x7cafc6;
    frost(x, y, w, 32, 6);
    sliced("shadow", x - 8, y - 8, w + 16, 48, 70, 5, 0xffffff);
    sliced("glass", x - 8, y - 8, w + 16, 48, 70, 5, tint);
    imageUI(effect, x, y, 32, 32, tint);
    auto glyph = [&](S id, float X, float Y, C col) {
        auto& s = sprites.at(id);
        imageUI(id, X, Y, s.w * .25f, s.h * .25f, col);
    };
    if (chinese)
        label(x + 32, y + 10, n ? "力量" : "速度", 9.2, n ? 0xff9688 : 0x9cd6fc);
    else
        glyph(effect + "-title", x + 32, y + 5, tint);
    int left = 59 - (int(T) + n * 18) % 50;
    float X = x + 32;
    for (char c : "0:" + to_string(left)) {
        glyph(c == ':' ? "digit-colon" : "digit-" + S(1, c), X, y + 16.25,
              left <= 30 ? 0xff5555 : 0xaaaaaa);
        X += c == ':' ? 2.5f : 5.5f;
    }
}
