#include "woodmetal/dual_gles.h"
#include "woodmetal/texture_manager.h"

#include <cstdio>
#include <cstdint>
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
    void (*DeleteProgram)(GLuint) = nullptr;
    void (*UseProgram)(GLuint) = nullptr;

    GLint (*GetAttribLocation)(GLuint, const char*) = nullptr;
    GLint (*GetUniformLocation)(GLuint, const char*) = nullptr;
    void (*Uniform1i)(GLint, GLint) = nullptr;

    void (*EnableVertexAttribArray)(GLuint) = nullptr;
    void (*VertexAttribPointer)(
        GLuint, GLint, GLenum, GLboolean, GLsizei, const void*
    ) = nullptr;

    void (*Viewport)(GLint, GLint, GLsizei, GLsizei) = nullptr;
    void (*ClearColor)(float, float, float, float) = nullptr;
    void (*Clear)(unsigned int) = nullptr;
    void (*DrawElements)(GLenum, GLsizei, GLenum, const void*) = nullptr;
    void (*Finish)() = nullptr;
    void (*ReadPixels)(
        GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*
    ) = nullptr;
    GLenum (*GetError)() = nullptr;
};

static void* library = nullptr;

template<typename T>
bool load(const char* name, T& fn) {
    fn = reinterpret_cast<T>(dlsym(library, name));
    return fn != nullptr;
}

bool loadGL(GL& gl) {
    library = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);

    if (!library)
        return false;

    return
        load("glGenBuffers", gl.GenBuffers) &&
        load("glBindBuffer", gl.BindBuffer) &&
        load("glBufferData", gl.BufferData) &&
        load("glCreateShader", gl.CreateShader) &&
        load("glShaderSource", gl.ShaderSource) &&
        load("glCompileShader", gl.CompileShader) &&
        load("glGetShaderiv", gl.GetShaderiv) &&
        load("glGetShaderInfoLog", gl.GetShaderInfoLog) &&
        load("glDeleteShader", gl.DeleteShader) &&
        load("glCreateProgram", gl.CreateProgram) &&
        load("glAttachShader", gl.AttachShader) &&
        load("glLinkProgram", gl.LinkProgram) &&
        load("glGetProgramiv", gl.GetProgramiv) &&
        load("glGetProgramInfoLog", gl.GetProgramInfoLog) &&
        load("glDeleteProgram", gl.DeleteProgram) &&
        load("glUseProgram", gl.UseProgram) &&
        load("glGetAttribLocation", gl.GetAttribLocation) &&
        load("glGetUniformLocation", gl.GetUniformLocation) &&
        load("glUniform1i", gl.Uniform1i) &&
        load("glEnableVertexAttribArray", gl.EnableVertexAttribArray) &&
        load("glVertexAttribPointer", gl.VertexAttribPointer) &&
        load("glViewport", gl.Viewport) &&
        load("glClearColor", gl.ClearColor) &&
        load("glClear", gl.Clear) &&
        load("glDrawElements", gl.DrawElements) &&
        load("glFinish", gl.Finish) &&
        load("glReadPixels", gl.ReadPixels) &&
        load("glGetError", gl.GetError);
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
        printf("Shader error:\n%s\n", log);
        gl.DeleteShader(shader);
        return 0;
    }

    printf("Shader compilation: SUCCESS\n");
    return shader;
}


bool checkPixel(
    GL& gl, int x, int y,
    int r, int g, int b
) {
    unsigned char pixel[4] = {};

    gl.ReadPixels(
        x, y, 1, 1,
        GL_RGBA, GL_UNSIGNED_BYTE,
        pixel
    );

    printf(
        "Pixel (%d,%d): R=%u G=%u B=%u A=%u\n",
        x, y, pixel[0], pixel[1], pixel[2], pixel[3]
    );

    auto close = [](int actual, int expected) {
        int difference = actual - expected;
        return difference >= -40 && difference <= 40;
    };

    return close(pixel[0], r) &&
           close(pixel[1], g) &&
           close(pixel[2], b);
}

int main() {
    printf("\n==============================\n");
    printf(" WOODMETAL 0.12 - TEXTURED\n");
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

    woodmetal::TextureManager textures;

    if (!textures.initialize()) {
        dlclose(library);
        gpu.shutdown();
        return 3;
    }

    const uint8_t pixels[] = {
        255,   0,   0, 255,
          0, 255,   0, 255,
          0,   0, 255, 255,
        255, 255,   0, 255
    };

    GLuint texture = textures.createTexture2D(2, 2, pixels);

    if (!texture || !textures.bind(texture, 0)) {
        printf("Texture: FAILED\n");
        textures.shutdown();
        dlclose(library);
        gpu.shutdown();
        return 4;
    }

    const char* vertexSource =
        "#version 300 es\n"
        "in vec2 position;\n"
        "in vec2 uv;\n"
        "out vec2 texCoord;\n"
        "void main() {\n"
        "    texCoord = uv;\n"
        "    gl_Position = vec4(position, 0.0, 1.0);\n"
        "}\n";

    const char* fragmentSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "in vec2 texCoord;\n"
        "uniform sampler2D imageTexture;\n"
        "out vec4 outputColor;\n"
        "void main() {\n"
        "    outputColor = texture(imageTexture, texCoord);\n"
        "}\n";

    GLuint vs = compileShader(gl, GL_VERTEX_SHADER, vertexSource);
    GLuint fs = compileShader(gl, GL_FRAGMENT_SHADER, fragmentSource);

    if (!vs || !fs) {
        if (vs) gl.DeleteShader(vs);
        if (fs) gl.DeleteShader(fs);
        textures.shutdown();
        dlclose(library);
        gpu.shutdown();
        return 5;
    }

    GLuint program = gl.CreateProgram();

    gl.AttachShader(program, vs);
    gl.AttachShader(program, fs);
    gl.LinkProgram(program);

    gl.DeleteShader(vs);
    gl.DeleteShader(fs);

    GLint linked = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &linked);

    if (!linked) {
        char log[1024] = {};
        gl.GetProgramInfoLog(program, sizeof(log), nullptr, log);
        printf("Pipeline link error:\n%s\n", log);

        gl.DeleteProgram(program);
        textures.shutdown();
        dlclose(library);
        gpu.shutdown();
        return 6;
    }

    printf("Textured Pipeline: SUCCESS\n");

    const float vertices[] = {
        // posição X,Y       UV
        -0.8f, -0.8f,         0.0f, 0.0f,
         0.8f, -0.8f,         1.0f, 0.0f,
         0.8f,  0.8f,         1.0f, 1.0f,
        -0.8f,  0.8f,         0.0f, 1.0f
    };

    const unsigned short indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    GLuint buffers[2] = {};
    gl.GenBuffers(2, buffers);

    gl.BindBuffer(GL_ARRAY_BUFFER, buffers[0]);
    gl.BufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[1]);
    gl.BufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW
    );

    gl.Viewport(0, 0, 256, 256);
    gl.ClearColor(0, 0, 0, 1);
    gl.Clear(GL_COLOR_BUFFER_BIT);

    gl.UseProgram(program);

    GLint position = gl.GetAttribLocation(program, "position");
    GLint uv = gl.GetAttribLocation(program, "uv");
    GLint sampler = gl.GetUniformLocation(program, "imageTexture");

    bool locationsOK = position >= 0 && uv >= 0 && sampler >= 0;

    if (locationsOK) {
        gl.Uniform1i(sampler, 0);

        gl.EnableVertexAttribArray(position);
        gl.VertexAttribPointer(
            position, 2, GL_FLOAT, 0,
            4 * sizeof(float), nullptr
        );

        gl.EnableVertexAttribArray(uv);
        gl.VertexAttribPointer(
            uv, 2, GL_FLOAT, 0,
            4 * sizeof(float),
            reinterpret_cast<const void*>(2 * sizeof(float))
        );

        gl.DrawElements(
            GL_TRIANGLES, 6,
            GL_UNSIGNED_SHORT, nullptr
        );
    }

    gl.Finish();

    printf("GPU draw: glDrawElements\n");

    // Amostras no centro de cada quadrante da textura.
    bool red = checkPixel(gl, 77, 77, 255, 0, 0);
    bool green = checkPixel(gl, 179, 77, 0, 255, 0);
    bool blue = checkPixel(gl, 77, 179, 0, 0, 255);
    bool yellow = checkPixel(gl, 179, 179, 255, 255, 0);

    GLenum error = gl.GetError();

    printf("UV coordinates: %s\n", locationsOK ? "SUCCESS" : "FAILED");
    printf("Red texel: %s\n", red ? "SUCCESS" : "FAILED");
    printf("Green texel: %s\n", green ? "SUCCESS" : "FAILED");
    printf("Blue texel: %s\n", blue ? "SUCCESS" : "FAILED");
    printf("Yellow texel: %s\n", yellow ? "SUCCESS" : "FAILED");
    printf("OpenGL error: 0x%x\n", error);

    bool success =
        locationsOK && red && green && blue && yellow && error == 0;

    gl.DeleteProgram(program);

    textures.destroy(texture);
    textures.shutdown();

    dlclose(library);
    library = nullptr;

    gpu.shutdown();

    printf(
        "\nWOODMETAL 0.12: %s\n",
        success ? "SUCCESS" : "FAILED"
    );

    return success ? 0 : 7;
}
