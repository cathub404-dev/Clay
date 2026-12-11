#include "woodmetal/dual_gles.h"

#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>

using GLuint = unsigned int;
using GLenum = unsigned int;
using GLint = int;
using GLsizei = int;
using GLsizeiptr = long;
using GLboolean = unsigned char;

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4
#define GL_FLOAT 0x1406
#define GL_TRIANGLES 0x0004
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_RGBA 0x1908
#define GL_UNSIGNED_BYTE 0x1401
#define GL_UNSIGNED_SHORT 0x1403

struct GL {
    void (*GenBuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindBuffer)(GLenum, GLuint) = nullptr;
    void (*BufferData)(GLenum, GLsizeiptr, const void*, GLenum) = nullptr;
    GLuint (*CreateShader)(GLenum) = nullptr;
    void (*ShaderSource)(GLuint, GLsizei, const char* const*, const GLint*) = nullptr;
    void (*CompileShader)(GLuint) = nullptr;
    void (*GetShaderiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*GetShaderInfoLog)(GLuint, GLsizei, GLsizei*, char*) = nullptr;
    void (*DeleteShader)(GLuint) = nullptr;
    GLuint (*CreateProgram)() = nullptr;
    void (*AttachShader)(GLuint, GLuint) = nullptr;
    void (*LinkProgram)(GLuint) = nullptr;
    void (*GetProgramiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*GetProgramInfoLog)(GLuint, GLsizei, GLsizei*, char*) = nullptr;
    void (*UseProgram)(GLuint) = nullptr;
    void (*DeleteProgram)(GLuint) = nullptr;
    GLint (*GetAttribLocation)(GLuint, const char*) = nullptr;
    void (*EnableVertexAttribArray)(GLuint) = nullptr;
    void (*VertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*) = nullptr;
    void (*Viewport)(GLint, GLint, GLsizei, GLsizei) = nullptr;
    void (*ClearColor)(float, float, float, float) = nullptr;
    void (*Clear)(unsigned int) = nullptr;
    void (*DrawElements)(GLenum, GLsizei, GLenum, const void*) = nullptr;
    void (*Finish)() = nullptr;
    void (*ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*) = nullptr;
    GLenum (*GetError)() = nullptr;
};

static void* library = nullptr;

template<typename T>
bool load(GL& gl, const char* name, T& fn) {
    fn = reinterpret_cast<T>(dlsym(library, name));
    return fn != nullptr;
}

bool loadGL(GL& gl) {
    library = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);
    if (!library) return false;

    return
        load(gl,"glGenBuffers",gl.GenBuffers) &&
        load(gl,"glBindBuffer",gl.BindBuffer) &&
        load(gl,"glBufferData",gl.BufferData) &&
        load(gl,"glCreateShader",gl.CreateShader) &&
        load(gl,"glShaderSource",gl.ShaderSource) &&
        load(gl,"glCompileShader",gl.CompileShader) &&
        load(gl,"glGetShaderiv",gl.GetShaderiv) &&
        load(gl,"glGetShaderInfoLog",gl.GetShaderInfoLog) &&
        load(gl,"glDeleteShader",gl.DeleteShader) &&
        load(gl,"glCreateProgram",gl.CreateProgram) &&
        load(gl,"glAttachShader",gl.AttachShader) &&
        load(gl,"glLinkProgram",gl.LinkProgram) &&
        load(gl,"glGetProgramiv",gl.GetProgramiv) &&
        load(gl,"glGetProgramInfoLog",gl.GetProgramInfoLog) &&
        load(gl,"glUseProgram",gl.UseProgram) &&
        load(gl,"glDeleteProgram",gl.DeleteProgram) &&
        load(gl,"glGetAttribLocation",gl.GetAttribLocation) &&
        load(gl,"glEnableVertexAttribArray",gl.EnableVertexAttribArray) &&
        load(gl,"glVertexAttribPointer",gl.VertexAttribPointer) &&
        load(gl,"glViewport",gl.Viewport) &&
        load(gl,"glClearColor",gl.ClearColor) &&
        load(gl,"glClear",gl.Clear) &&
        load(gl,"glDrawElements",gl.DrawElements) &&
        load(gl,"glFinish",gl.Finish) &&
        load(gl,"glReadPixels",gl.ReadPixels) &&
        load(gl,"glGetError",gl.GetError);
}

GLuint compileShader(GL& gl, GLenum type, const char* source) {
    GLuint shader = gl.CreateShader(type);
    gl.ShaderSource(shader, 1, &source, nullptr);
    gl.CompileShader(shader);

    GLint status = 0;
    gl.GetShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (!status) {
        char log[1024] = {};
        gl.GetShaderInfoLog(shader, sizeof(log), nullptr, log);
        printf("Shader compilation error:\n%s\n", log);
        gl.DeleteShader(shader);
        return 0;
    }

    printf("Shader compilation: SUCCESS\n");
    return shader;
}

int main() {
    printf("\n==============================\n");
    printf(" WOODMETAL 0.10 - PIPELINE\n");
    printf("==============================\n");

    WoodMetal::DualGLES gpu;

    if (!gpu.initialize(3))
        return 1;

    GL gl;

    if (!loadGL(gl)) {
        printf("OpenGL functions: FAILED\n");
        gpu.shutdown();
        return 2;
    }

    const char* vertexShader =
        "#version 300 es\n"
        "in vec3 position;\n"
        "void main(){\n"
        "gl_Position=vec4(position,1.0);\n"
        "}\n";

    const char* fragmentShader =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 outputColor;\n"
        "void main(){\n"
        "outputColor=vec4(1.0,0.0,0.0,1.0);\n"
        "}\n";

    GLuint vs = compileShader(gl, GL_VERTEX_SHADER, vertexShader);
    GLuint fs = compileShader(gl, GL_FRAGMENT_SHADER, fragmentShader);

    if (!vs || !fs) {
        gpu.shutdown();
        return 3;
    }

    GLuint program = gl.CreateProgram();
    gl.AttachShader(program, vs);
    gl.AttachShader(program, fs);
    gl.LinkProgram(program);

    GLint linked = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &linked);

    gl.DeleteShader(vs);
    gl.DeleteShader(fs);

    if (!linked) {
        char log[1024] = {};
        gl.GetProgramInfoLog(program, sizeof(log), nullptr, log);
        printf("Pipeline link error:\n%s\n", log);
        gl.DeleteProgram(program);
        gpu.shutdown();
        return 4;
    }

    printf("Graphics Pipeline: SUCCESS\n");

    const float vertices[] = {
         0.0f,  0.7f, 0.0f,
        -0.7f, -0.7f, 0.0f,
         0.7f, -0.7f, 0.0f
    };

    const unsigned short indices[] = {0, 1, 2};

    GLuint buffers[2] = {};
    gl.GenBuffers(2, buffers);

    gl.BindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    gl.BufferData(GL_ARRAY_BUFFER, sizeof(vertices),
                  vertices, GL_STATIC_DRAW);

    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices),
                  indices, GL_STATIC_DRAW);

    gl.Viewport(0, 0, 256, 256);
    gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gl.Clear(GL_COLOR_BUFFER_BIT);

    gl.UseProgram(program);

    GLint position = gl.GetAttribLocation(program, "position");
    gl.EnableVertexAttribArray(position);
    gl.VertexAttribPointer(position, 3, GL_FLOAT, 0, 0, nullptr);

    gl.DrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_SHORT, nullptr);
    gl.Finish();

    unsigned char pixel[4] = {};
    gl.ReadPixels(128, 128, 1, 1, GL_RGBA,
                  GL_UNSIGNED_BYTE, pixel);

    GLenum error = gl.GetError();

    printf("GPU draw: glDrawElements\n");
    printf("Center pixel: R=%u G=%u B=%u A=%u\n",
           pixel[0], pixel[1], pixel[2], pixel[3]);
    printf("OpenGL error: 0x%x\n", error);

    bool success =
        error == 0 &&
        pixel[0] > 200 &&
        pixel[1] < 50 &&
        pixel[2] < 50;

    gl.DeleteProgram(program);

    gl.BindBuffer(GL_ARRAY_BUFFER, 0);
    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    gpu.shutdown();

    if (library) {
        dlclose(library);
        library = nullptr;
    }

    printf("\nWOODMETAL 0.10: %s\n",
           success ? "SUCCESS" : "FAILED");

    return success ? 0 : 5;
}
