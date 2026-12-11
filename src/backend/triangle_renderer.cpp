#include "woodmetal/backend/triangle_renderer.h"

#include <dlfcn.h>
#include <cstdio>
#include <cstring>

namespace woodmetal {

using GLuint = unsigned int;
using GLint = int;
using GLenum = unsigned int;
using GLsizei = int;
using GLfloat = float;
using GLboolean = unsigned char;

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_FLOAT 0x1406
#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_TRIANGLES 0x0004
#define GL_RGBA 0x1908
#define GL_UNSIGNED_BYTE 0x1401

struct GLFunctions {
    GLuint (*createShader)(GLenum) = nullptr;
    void (*shaderSource)(GLuint, GLsizei, const char**, const GLint*) = nullptr;
    void (*compileShader)(GLuint) = nullptr;
    void (*getShaderiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*getShaderInfoLog)(GLuint, GLsizei, GLsizei*, char*) = nullptr;
    void (*deleteShader)(GLuint) = nullptr;

    GLuint (*createProgram)() = nullptr;
    void (*attachShader)(GLuint, GLuint) = nullptr;
    void (*linkProgram)(GLuint) = nullptr;
    void (*getProgramiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*getProgramInfoLog)(GLuint, GLsizei, GLsizei*, char*) = nullptr;
    void (*useProgram)(GLuint) = nullptr;
    void (*deleteProgram)(GLuint) = nullptr;

    GLint (*getAttribLocation)(GLuint, const char*) = nullptr;
    void (*enableVertexAttribArray)(GLuint) = nullptr;
    void (*vertexAttribPointer)(GLuint, GLint, GLenum, GLboolean,
                                GLsizei, const void*) = nullptr;

    void (*viewport)(GLint, GLint, GLsizei, GLsizei) = nullptr;
    void (*clearColor)(GLfloat, GLfloat, GLfloat, GLfloat) = nullptr;
    void (*clear)(GLenum) = nullptr;
    void (*drawArrays)(GLenum, GLint, GLsizei) = nullptr;
    void (*finish)() = nullptr;
    void (*readPixels)(GLint, GLint, GLsizei, GLsizei,
                       GLenum, GLenum, void*) = nullptr;
    GLenum (*getError)() = nullptr;
};

template<typename T>
static bool loadFunction(void* lib, T& fn, const char* name) {
    fn = reinterpret_cast<T>(dlsym(lib, name));
    if (!fn) std::printf("Missing GLES function: %s\n", name);
    return fn != nullptr;
}

static GLuint compileShader(GLFunctions& gl, GLenum type,
                            const char* source) {
    GLuint shader = gl.createShader(type);
    if (!shader) return 0;

    gl.shaderSource(shader, 1, &source, nullptr);
    gl.compileShader(shader);

    GLint status = 0;
    gl.getShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (!status) {
        char log[1024] = {};
        GLsizei length = 0;
        gl.getShaderInfoLog(shader, sizeof(log), &length, log);
        std::printf("Shader compilation failed:\n%s\n", log);
        gl.deleteShader(shader);
        return 0;
    }

    return shader;
}

bool TriangleRenderer::renderAndVerify() {
    void* lib = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);
    if (!lib) {
        std::puts("Could not load GLESv2.");
        return false;
    }

    GLFunctions gl;
    bool loaded = true;

#define LOAD(member, symbol) \
    loaded = loadFunction(lib, gl.member, symbol) && loaded

    LOAD(createShader, "glCreateShader");
    LOAD(shaderSource, "glShaderSource");
    LOAD(compileShader, "glCompileShader");
    LOAD(getShaderiv, "glGetShaderiv");
    LOAD(getShaderInfoLog, "glGetShaderInfoLog");
    LOAD(deleteShader, "glDeleteShader");

    LOAD(createProgram, "glCreateProgram");
    LOAD(attachShader, "glAttachShader");
    LOAD(linkProgram, "glLinkProgram");
    LOAD(getProgramiv, "glGetProgramiv");
    LOAD(getProgramInfoLog, "glGetProgramInfoLog");
    LOAD(useProgram, "glUseProgram");
    LOAD(deleteProgram, "glDeleteProgram");

    LOAD(getAttribLocation, "glGetAttribLocation");
    LOAD(enableVertexAttribArray, "glEnableVertexAttribArray");
    LOAD(vertexAttribPointer, "glVertexAttribPointer");

    LOAD(viewport, "glViewport");
    LOAD(clearColor, "glClearColor");
    LOAD(clear, "glClear");
    LOAD(drawArrays, "glDrawArrays");
    LOAD(finish, "glFinish");
    LOAD(readPixels, "glReadPixels");
    LOAD(getError, "glGetError");

#undef LOAD

    if (!loaded) {
        dlclose(lib);
        return false;
    }

    const char* vertexSource =
        "attribute vec2 aPosition;\n"
        "void main() {\n"
        "    gl_Position = vec4(aPosition, 0.0, 1.0);\n"
        "}\n";

    const char* fragmentSource =
        "precision mediump float;\n"
        "void main() {\n"
        "    gl_FragColor = vec4(0.10, 0.80, 0.20, 1.0);\n"
        "}\n";

    GLuint vs = compileShader(gl, GL_VERTEX_SHADER, vertexSource);
    GLuint fs = compileShader(gl, GL_FRAGMENT_SHADER, fragmentSource);

    if (!vs || !fs) {
        if (vs) gl.deleteShader(vs);
        if (fs) gl.deleteShader(fs);
        dlclose(lib);
        return false;
    }

    GLuint program = gl.createProgram();
    gl.attachShader(program, vs);
    gl.attachShader(program, fs);
    gl.linkProgram(program);

    GLint linked = 0;
    gl.getProgramiv(program, GL_LINK_STATUS, &linked);

    gl.deleteShader(vs);
    gl.deleteShader(fs);

    if (!linked) {
        char log[1024] = {};
        GLsizei length = 0;
        gl.getProgramInfoLog(program, sizeof(log), &length, log);
        std::printf("Program link failed:\n%s\n", log);
        gl.deleteProgram(program);
        dlclose(lib);
        return false;
    }

    const GLfloat vertices[] = {
        -0.8f, -0.8f,
         0.8f, -0.8f,
         0.0f,  0.8f
    };

    GLint position = gl.getAttribLocation(program, "aPosition");
    if (position < 0) {
        std::puts("Could not find aPosition.");
        gl.deleteProgram(program);
        dlclose(lib);
        return false;
    }

    unsigned char pixel[4] = {};

    gl.viewport(0, 0, 64, 64);
    gl.clearColor(0.05f, 0.05f, 0.05f, 1.0f);
    gl.clear(GL_COLOR_BUFFER_BIT);

    gl.useProgram(program);
    gl.enableVertexAttribArray(static_cast<GLuint>(position));
    gl.vertexAttribPointer(static_cast<GLuint>(position), 2,
                           GL_FLOAT, 0, 0, vertices);

    gl.drawArrays(GL_TRIANGLES, 0, 3);
    gl.finish();

    // Read the center pixel to verify the rendered triangle.
    gl.readPixels(32, 32, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

    GLenum error = gl.getError();

    gl.deleteProgram(program);
    dlclose(lib);

    std::printf("Center pixel RGBA: %u, %u, %u, %u\n",
                pixel[0], pixel[1], pixel[2], pixel[3]);

    bool pixelMatches =
        pixel[1] > 150 &&
        pixel[1] > pixel[0] * 2 &&
        pixel[1] > pixel[2] * 2;

    if (error != 0) {
        std::printf("OpenGL error: 0x%X\n", error);
        return false;
    }

    return pixelMatches;
}

}
