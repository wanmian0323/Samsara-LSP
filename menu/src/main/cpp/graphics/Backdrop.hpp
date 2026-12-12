#pragma once
// Blur only the current GLSurfaceView. Never capture a different window.
struct Backdrop {
    GLuint program = 0, texture[3]{}, fbo[2]{};
    int width = 0, height = 0;
    static GLuint shader(GLenum type, const char* src) {
        GLuint s = glCreateShader(type);
        glShaderSource(s, 1, &src, nullptr);
        glCompileShader(s);
        GLint ok;
        glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            glDeleteShader(s);
            return 0;
        }
        return s;
    }
    bool prepare(int w, int h) {
        if (!program) {
            const char* vertex = R"(#version 300 es
out vec2 uv;
void main(){
 uv=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));
 gl_Position=vec4(uv*2.0-1.0,0.,1.);
})";
            const char* fragment = R"(#version 300 es
precision highp float;
uniform sampler2D scene;
uniform vec2 stepUV;
in vec2 uv;
out vec4 outputColor;
void main(){
 vec4 sum=vec4(0.0);float norm=0.;
 for(int i=-7;i<=7;i++){
  float x=float(i),k=exp(-x*x/23.);
  sum+=texture(scene,uv+stepUV*x)*k;norm+=k;
 }
 outputColor=sum/norm;
})";
            GLuint v = shader(GL_VERTEX_SHADER, vertex), f = shader(GL_FRAGMENT_SHADER, fragment);
            if (!v || !f)
                return false;
            program = glCreateProgram();
            glAttachShader(program, v);
            glAttachShader(program, f);
            glLinkProgram(program);
            glDeleteShader(v);
            glDeleteShader(f);
            GLint ok;
            glGetProgramiv(program, GL_LINK_STATUS, &ok);
            if (!ok) {
                glDeleteProgram(program);
                program = 0;
                return false;
            }
            glGenTextures(3, texture);
            glGenFramebuffers(2, fbo);
        }
        if (w == width && h == height)
            return true;
        for (int i = 0; i < 3; i++) {
            glBindTexture(GL_TEXTURE_2D, texture[i]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, i ? w / 2 : w, i ? h / 2 : h, 0, GL_RGBA,
                         GL_UNSIGNED_BYTE, nullptr);
            if (i) {
                glBindFramebuffer(GL_FRAMEBUFFER, fbo[i - 1]);
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture[i], 0);
                bool valid = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
                if (!valid)
                    return false;
            }
        }
        width = w;
        height = h;
        return true;
    }
    void pass() {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture[0]);
        glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, width, height);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_BLEND);
        glUseProgram(program);
        glViewport(0, 0, width / 2, height / 2);
        for (int i = 0; i < 2; i++) {
            glBindFramebuffer(GL_FRAMEBUFFER, fbo[i]);
            glBindTexture(GL_TEXTURE_2D, texture[i]);
            glUniform2f(glGetUniformLocation(program, "stepUV"), i ? 0 : 2.5f / width,
                        i ? 2.5f / height : 0);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
} blur;

static void snapshotScene() {
    auto size = ImGui::GetIO().DisplaySize;
    if (blur.prepare(int(size.x), int(size.y))) {
        dl->AddCallback([](const ImDrawList*, const ImDrawCmd*) { blur.pass(); }, nullptr);
        dl->AddCallback(ImGui::GetPlatformIO().DrawCallback_ResetRenderState, nullptr);
    }
}
static void frost(float x, float y, float w, float h, float r, float amount = 1) {
    if (!blur.width || h <= 0)
        return;
    auto a = pt(x, y), b = pt(x + w, y + h);
    dl->AddImageRounded(blur.texture[2], a, b, V(a.x / blur.width, 1 - a.y / blur.height),
                        V(b.x / blur.width, 1 - b.y / blur.height), color(0xffffff, amount), r * z);
}
