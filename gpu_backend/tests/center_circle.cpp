#include "woodmetal/dual_gles.h"

#include <cstdio>
#include <vector>
#include <cmath>
#include <dlfcn.h>

using GLuint = unsigned int;
using GLenum = unsigned int;
using GLint = int;
using GLsizei = int;
using GLsizeiptr = long;

#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E4
#define GL_FLOAT 0x1406
#define GL_TRIANGLE_FAN 0x0006
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_RGBA 0x1908
#define GL_UNSIGNED_BYTE 0x1401
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82

struct GL {
    void (*GenBuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindBuffer)(GLenum, GLuint) = nullptr;
    void (*BufferData)(GLenum, GLsizeiptr, const void*, GLenum) = nullptr;
    GLuint (*CreateShader)(GLenum) = nullptr;
    void (*ShaderSource)(GLuint, GLsizei, const char* const*, const GLint*) = nullptr;
    void (*CompileShader)(GLuint) = nullptr;
    void (*GetShaderiv)(GLuint, GLenum, GLint*) = nullptr;
    GLuint (*CreateProgram)() = nullptr;
    void (*AttachShader)(GLuint, GLuint) = nullptr;
    void (*LinkProgram)(GLuint) = nullptr;
    void (*GetProgramiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*UseProgram)(GLuint) = nullptr;
    GLint (*GetAttribLocation)(GLuint, const char*) = nullptr;
    void (*EnableVertexAttribArray)(GLuint) = nullptr;
    void (*VertexAttribPointer)(GLuint, GLint, GLenum, unsigned char, GLsizei, const void*) = nullptr;
    void (*Viewport)(GLint, GLint, GLsizei, GLsizei) = nullptr;
    void (*ClearColor)(float, float, float, float) = nullptr;
    void (*Clear)(unsigned int) = nullptr;
    void (*DrawArrays)(GLenum, GLint, GLsizei) = nullptr;
    void (*ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*) = nullptr;
    GLenum (*GetError)() = nullptr;
};

void* lib = nullptr;

template<typename T>
bool load(const char* name, T& fn) {
    fn = reinterpret_cast<T>(dlsym(lib, name));
    return fn != nullptr;
}

bool loadGL(GL& gl) {
    lib = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);
    if (!lib) return false;

    return
        load("glGenBuffers", gl.GenBuffers) &&
        load("glBindBuffer", gl.BindBuffer) &&
        load("glBufferData", gl.BufferData) &&
        load("glCreateShader", gl.CreateShader) &&
        load("glShaderSource", gl.ShaderSource) &&
        load("glCompileShader", gl.CompileShader) &&
        load("glGetShaderiv", gl.GetShaderiv) &&
        load("glCreateProgram", gl.CreateProgram) &&
        load("glAttachShader", gl.AttachShader) &&
        load("glLinkProgram", gl.LinkProgram) &&
        load("glGetProgramiv", gl.GetProgramiv) &&
        load("glUseProgram", gl.UseProgram) &&
        load("glGetAttribLocation", gl.GetAttribLocation) &&
        load("glEnableVertexAttribArray", gl.EnableVertexAttribArray) &&
        load("glVertexAttribPointer", gl.VertexAttribPointer) &&
        load("glViewport", gl.Viewport) &&
        load("glClearColor", gl.ClearColor) &&
        load("glClear", gl.Clear) &&
        load("glDrawArrays", gl.DrawArrays) &&
        load("glReadPixels", gl.ReadPixels) &&
        load("glGetError", gl.GetError);
}

int main() {
    printf("\nWOODMETAL - CENTER RED CIRCLE\n");

    WoodMetal::DualGLES gpu;
    if (!gpu.initialize(3)) return 1;

    GL gl;
    if (!loadGL(gl)) {
        gpu.shutdown();
        return 2;
    }

    const char* vs =
        "#version 300 es\n"
        "in vec2 position;\n"
        "void main(){ gl_Position=vec4(position,0.0,1.0); }\n";

    const char* fs =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 color;\n"
        "void main(){ color=vec4(1.0,0.0,0.0,1.0); }\n";

    GLuint vertex = gl.CreateShader(GL_VERTEX_SHADER);
    gl.ShaderSource(vertex, 1, &vs, nullptr);
    gl.CompileShader(vertex);

    GLint compiled = 0;
    gl.GetShaderiv(vertex, GL_COMPILE_STATUS, &compiled);
    if (!compiled) return 3;

    GLuint fragment = gl.CreateShader(GL_FRAGMENT_SHADER);
    gl.ShaderSource(fragment, 1, &fs, nullptr);
    gl.CompileShader(fragment);
    gl.GetShaderiv(fragment, GL_COMPILE_STATUS, &compiled);
    if (!compiled) return 4;

    GLuint program = gl.CreateProgram();
    gl.AttachShader(program, vertex);
    gl.AttachShader(program, fragment);
    gl.LinkProgram(program);

    GLint linked = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) return 5;

    // 128x128 pixels dentro de um framebuffer 256x256.
    // Centro: (128,128). Raio: 64 pixels.
    const float radius = 64.0f / 128.0f;
    const int segments = 128;

    std::vector<float> vertices;
    vertices.reserve((segments + 2) * 2);

    vertices.push_back(0.0f);
    vertices.push_back(0.0f);

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * 3.14159265358979323846f *
                      i / segments;

        vertices.push_back(radius * cosf(angle));
        vertices.push_back(radius * sinf(angle));
    }

    GLuint vbo = 0;
    gl.GenBuffers(1, &vbo);
    gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
    gl.BufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    gl.Viewport(0, 0, 256, 256);
    gl.ClearColor(0, 0, 0, 1);
    gl.Clear(GL_COLOR_BUFFER_BIT);

    gl.UseProgram(program);

    GLint position = gl.GetAttribLocation(program, "position");
    if (position < 0) return 6;

    gl.EnableVertexAttribArray(position);
    gl.VertexAttribPointer(
        position, 2, GL_FLOAT, 0, 0, nullptr
    );

    gl.DrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);

    unsigned char center[4] = {};
    gl.ReadPixels(128, 128, 1, 1, GL_RGBA,
                  GL_UNSIGNED_BYTE, center);

    unsigned char outside[4] = {};
    gl.ReadPixels(10, 10, 1, 1, GL_RGBA,
                  GL_UNSIGNED_BYTE, outside);

    GLenum error = gl.GetError();

    printf("GPU: %s\n", gpu.renderer());
    printf("Primitive: GL_TRIANGLE_FAN\n");
    printf("Circle: 128 x 128 pixels\n");
    printf("Center: R=%u G=%u B=%u A=%u\n",
           center[0], center[1], center[2], center[3]);
    printf("Outside: R=%u G=%u B=%u A=%u\n",
           outside[0], outside[1], outside[2], outside[3]);
    printf("OpenGL error: 0x%x\n", error);

    bool success =
        error == 0 &&
        center[0] > 240 &&
        center[1] < 10 &&
        center[2] < 10 &&
        outside[0] < 10;

    dlclose(lib);
    gpu.shutdown();

    printf("CENTER CIRCLE: %s\n",
           success ? "SUCCESS" : "FAILED");

    return success ? 0 : 7;
}
