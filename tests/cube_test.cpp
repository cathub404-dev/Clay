
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <dlfcn.h>

// ============================================================
// WOODMETAL 0.4 - POWER VR GE8322
// OpenGL ES 3.2 Cube Renderer
// ============================================================

// EGL types
using EGLBoolean = unsigned int;
using EGLint = int;
using EGLenum = unsigned int;
using EGLDisplay = void*;
using EGLConfig = void*;
using EGLSurface = void*;
using EGLContext = void*;

// EGL constants
#define EGL_NONE 0x3038
#define EGL_DEFAULT_DISPLAY 0
#define EGL_OPENGL_ES_API 0x30A0
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES3_BIT 0x0040
#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056
#define EGL_DEPTH_SIZE 0x3025
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_CONTEXT_MINOR_VERSION 0x30FB

// GL types
using GLenum = unsigned int;
using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLushort = unsigned short;
using GLboolean = unsigned char;
using GLbitfield = unsigned int;
using GLfloat = float;
using GLchar = char;
using GLsizeiptr = std::ptrdiff_t;
using GLintptr = std::ptrdiff_t;

// GL constants
#define GL_VENDOR 0x1F00
#define GL_RENDERER 0x1F01
#define GL_VERSION 0x1F02
#define GL_SHADING_LANGUAGE_VERSION 0x8B8C

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84

#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4

#define GL_FLOAT 0x1406
#define GL_TRIANGLES 0x0004
#define GL_UNSIGNED_SHORT 0x1403

#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_DEPTH_BUFFER_BIT 0x0100
#define GL_DEPTH_TEST 0x0B71
#define GL_LESS 0x0201

#define GL_RGBA 0x1908
#define GL_UNSIGNED_BYTE 0x1401
#define GL_NO_ERROR 0

// ============================================================
// EGL FUNCTIONS
// ============================================================

using PFN_eglGetDisplay =
    EGLDisplay (*)(void*);

using PFN_eglInitialize =
    EGLBoolean (*)(EGLDisplay, EGLint*, EGLint*);

using PFN_eglBindAPI =
    EGLBoolean (*)(EGLenum);

using PFN_eglChooseConfig =
    EGLBoolean (*)(EGLDisplay, const EGLint*,
                   EGLConfig*, EGLint, EGLint*);

using PFN_eglCreatePbufferSurface =
    EGLSurface (*)(EGLDisplay, EGLConfig, const EGLint*);

using PFN_eglCreateContext =
    EGLContext (*)(EGLDisplay, EGLConfig,
                   EGLContext, const EGLint*);

using PFN_eglMakeCurrent =
    EGLBoolean (*)(EGLDisplay, EGLSurface,
                   EGLSurface, EGLContext);

using PFN_eglDestroyContext =
    EGLBoolean (*)(EGLDisplay, EGLContext);

using PFN_eglDestroySurface =
    EGLBoolean (*)(EGLDisplay, EGLSurface);

using PFN_eglTerminate =
    EGLBoolean (*)(EGLDisplay);

using PFN_eglGetError =
    EGLint (*)();

struct EGLFunctions {
    PFN_eglGetDisplay getDisplay = nullptr;
    PFN_eglInitialize initialize = nullptr;
    PFN_eglBindAPI bindAPI = nullptr;
    PFN_eglChooseConfig chooseConfig = nullptr;
    PFN_eglCreatePbufferSurface createSurface = nullptr;
    PFN_eglCreateContext createContext = nullptr;
    PFN_eglMakeCurrent makeCurrent = nullptr;
    PFN_eglDestroyContext destroyContext = nullptr;
    PFN_eglDestroySurface destroySurface = nullptr;
    PFN_eglTerminate terminate = nullptr;
    PFN_eglGetError getError = nullptr;
};

static bool loadEGLFunction(
    void* library,
    const char* name,
    void** destination
) {
    *destination = dlsym(library, name);

    if (!*destination) {
        std::printf("Missing EGL function: %s\n", name);
        return false;
    }

    return true;
}

static bool loadEGLFunctions(
    void* library,
    EGLFunctions& e
) {
    bool ok = true;

#define LOAD_EGL(member, symbol) \
    ok &= loadEGLFunction( \
        library, symbol, \
        reinterpret_cast<void**>(&e.member))

    LOAD_EGL(getDisplay, "eglGetDisplay");
    LOAD_EGL(initialize, "eglInitialize");
    LOAD_EGL(bindAPI, "eglBindAPI");
    LOAD_EGL(chooseConfig, "eglChooseConfig");
    LOAD_EGL(createSurface, "eglCreatePbufferSurface");
    LOAD_EGL(createContext, "eglCreateContext");
    LOAD_EGL(makeCurrent, "eglMakeCurrent");
    LOAD_EGL(destroyContext, "eglDestroyContext");
    LOAD_EGL(destroySurface, "eglDestroySurface");
    LOAD_EGL(terminate, "eglTerminate");
    LOAD_EGL(getError, "eglGetError");

#undef LOAD_EGL

    return ok;
}

// ============================================================
// GLES FUNCTIONS
// ============================================================

struct GLFunctions {
    const unsigned char* (*GetString)(GLenum) = nullptr;
    GLenum (*GetError)() = nullptr;

    void (*Viewport)(GLint, GLint, GLsizei, GLsizei) = nullptr;
    void (*Enable)(GLenum) = nullptr;
    void (*DepthFunc)(GLenum) = nullptr;
    void (*ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat) = nullptr;
    void (*Clear)(GLbitfield) = nullptr;
    void (*Finish)() = nullptr;
    void (*ReadPixels)(
        GLint, GLint, GLsizei, GLsizei,
        GLenum, GLenum, void*
    ) = nullptr;

    GLuint (*CreateShader)(GLenum) = nullptr;
    void (*ShaderSource)(
        GLuint, GLsizei, const GLchar* const*, const GLint*
    ) = nullptr;
    void (*CompileShader)(GLuint) = nullptr;
    void (*GetShaderiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*GetShaderInfoLog)(
        GLuint, GLsizei, GLsizei*, GLchar*
    ) = nullptr;
    void (*DeleteShader)(GLuint) = nullptr;

    GLuint (*CreateProgram)() = nullptr;
    void (*AttachShader)(GLuint, GLuint) = nullptr;
    void (*LinkProgram)(GLuint) = nullptr;
    void (*GetProgramiv)(GLuint, GLenum, GLint*) = nullptr;
    void (*GetProgramInfoLog)(
        GLuint, GLsizei, GLsizei*, GLchar*
    ) = nullptr;
    void (*UseProgram)(GLuint) = nullptr;
    void (*DeleteProgram)(GLuint) = nullptr;

    GLint (*GetUniformLocation)(
        GLuint, const GLchar*
    ) = nullptr;

    void (*UniformMatrix4fv)(
        GLint, GLsizei, GLboolean, const GLfloat*
    ) = nullptr;

    void (*GenVertexArrays)(GLsizei, GLuint*) = nullptr;
    void (*BindVertexArray)(GLuint) = nullptr;
    void (*DeleteVertexArrays)(GLsizei, const GLuint*) = nullptr;

    void (*GenBuffers)(GLsizei, GLuint*) = nullptr;
    void (*BindBuffer)(GLenum, GLuint) = nullptr;
    void (*BufferData)(
        GLenum, GLsizeiptr, const void*, GLenum
    ) = nullptr;
    void (*DeleteBuffers)(GLsizei, const GLuint*) = nullptr;

    void (*EnableVertexAttribArray)(GLuint) = nullptr;
    void (*VertexAttribPointer)(
        GLuint, GLint, GLenum, GLboolean,
        GLsizei, const void*
    ) = nullptr;

    void (*DrawElements)(
        GLenum, GLsizei, GLenum, const void*
    ) = nullptr;
};

static bool loadGLFunction(
    void* library,
    const char* name,
    void** destination
) {
    *destination = dlsym(library, name);

    if (!*destination) {
        std::printf("Missing GLES function: %s\n", name);
        return false;
    }

    return true;
}

static bool loadGLFunctions(
    void* library,
    GLFunctions& g
) {
    bool ok = true;

#define LOAD_GL(member, symbol) \
    ok &= loadGLFunction( \
        library, symbol, \
        reinterpret_cast<void**>(&g.member))

    LOAD_GL(GetString, "glGetString");
    LOAD_GL(GetError, "glGetError");

    LOAD_GL(Viewport, "glViewport");
    LOAD_GL(Enable, "glEnable");
    LOAD_GL(DepthFunc, "glDepthFunc");
    LOAD_GL(ClearColor, "glClearColor");
    LOAD_GL(Clear, "glClear");
    LOAD_GL(Finish, "glFinish");
    LOAD_GL(ReadPixels, "glReadPixels");

    LOAD_GL(CreateShader, "glCreateShader");
    LOAD_GL(ShaderSource, "glShaderSource");
    LOAD_GL(CompileShader, "glCompileShader");
    LOAD_GL(GetShaderiv, "glGetShaderiv");
    LOAD_GL(GetShaderInfoLog, "glGetShaderInfoLog");
    LOAD_GL(DeleteShader, "glDeleteShader");

    LOAD_GL(CreateProgram, "glCreateProgram");
    LOAD_GL(AttachShader, "glAttachShader");
    LOAD_GL(LinkProgram, "glLinkProgram");
    LOAD_GL(GetProgramiv, "glGetProgramiv");
    LOAD_GL(GetProgramInfoLog, "glGetProgramInfoLog");
    LOAD_GL(UseProgram, "glUseProgram");
    LOAD_GL(DeleteProgram, "glDeleteProgram");

    LOAD_GL(GetUniformLocation, "glGetUniformLocation");
    LOAD_GL(UniformMatrix4fv, "glUniformMatrix4fv");

    LOAD_GL(GenVertexArrays, "glGenVertexArrays");
    LOAD_GL(BindVertexArray, "glBindVertexArray");
    LOAD_GL(DeleteVertexArrays, "glDeleteVertexArrays");

    LOAD_GL(GenBuffers, "glGenBuffers");
    LOAD_GL(BindBuffer, "glBindBuffer");
    LOAD_GL(BufferData, "glBufferData");
    LOAD_GL(DeleteBuffers, "glDeleteBuffers");

    LOAD_GL(EnableVertexAttribArray, "glEnableVertexAttribArray");
    LOAD_GL(VertexAttribPointer, "glVertexAttribPointer");

    LOAD_GL(DrawElements, "glDrawElements");

#undef LOAD_GL

    return ok;
}

// ============================================================
// MATRIX 4x4
// Column-major matrices
// ============================================================

struct Matrix4 {
    GLfloat m[16] = {};

    static Matrix4 identity() {
        Matrix4 r;

        r.m[0] = 1.0f;
        r.m[5] = 1.0f;
        r.m[10] = 1.0f;
        r.m[15] = 1.0f;

        return r;
    }

    static Matrix4 perspective(
        GLfloat fov,
        GLfloat aspect,
        GLfloat nearPlane,
        GLfloat farPlane
    ) {
        Matrix4 r;

        const GLfloat pi = 3.14159265359f;
        GLfloat f = 1.0f / std::tan(fov * pi / 360.0f);

        r.m[0] = f / aspect;
        r.m[5] = f;
        r.m[10] = (farPlane + nearPlane) /
                  (nearPlane - farPlane);
        r.m[11] = -1.0f;
        r.m[14] = (2.0f * farPlane * nearPlane) /
                  (nearPlane - farPlane);

        return r;
    }

    static Matrix4 translation(
        GLfloat x,
        GLfloat y,
        GLfloat z
    ) {
        Matrix4 r = identity();

        r.m[12] = x;
        r.m[13] = y;
        r.m[14] = z;

        return r;
    }

    static Matrix4 rotationX(GLfloat angle) {
        Matrix4 r = identity();

        GLfloat c = std::cos(angle);
        GLfloat s = std::sin(angle);

        r.m[5] = c;
        r.m[6] = s;
        r.m[9] = -s;
        r.m[10] = c;

        return r;
    }

    static Matrix4 rotationY(GLfloat angle) {
        Matrix4 r = identity();

        GLfloat c = std::cos(angle);
        GLfloat s = std::sin(angle);

        r.m[0] = c;
        r.m[2] = -s;
        r.m[8] = s;
        r.m[10] = c;

        return r;
    }

    static Matrix4 multiply(
        const Matrix4& a,
        const Matrix4& b
    ) {
        Matrix4 r;

        for (int col = 0; col < 4; ++col) {
            for (int row = 0; row < 4; ++row) {
                for (int k = 0; k < 4; ++k) {
                    r.m[col * 4 + row] +=
                        a.m[k * 4 + row] *
                        b.m[col * 4 + k];
                }
            }
        }

        return r;
    }
};

// ============================================================
// SHADER COMPILATION
// ============================================================

static GLuint compileShader(
    GLFunctions& gl,
    GLenum type,
    const char* source
) {
    GLuint shader = gl.CreateShader(type);

    if (!shader) {
        std::puts("Shader creation failed");
        return 0;
    }

    gl.ShaderSource(shader, 1, &source, nullptr);
    gl.CompileShader(shader);

    GLint status = 0;

    gl.GetShaderiv(
        shader,
        GL_COMPILE_STATUS,
        &status
    );

    if (!status) {
        char log[2048] = {};

        gl.GetShaderInfoLog(
            shader,
            sizeof(log),
            nullptr,
            log
        );

        std::printf("Shader compilation error:\n%s\n", log);

        gl.DeleteShader(shader);
        return 0;
    }

    return shader;
}

// ============================================================
// CUBE DATA
// 24 vertices, 36 indices
// Position XYZ + Color RGB
// ============================================================

static const GLfloat cubeVertices[] = {
    // Front
    -1,-1, 1,  1,0,0,
     1,-1, 1,  1,0,0,
     1, 1, 1,  1,0,0,
    -1, 1, 1,  1,0,0,

    // Back
    -1,-1,-1,  0,1,0,
    -1, 1,-1,  0,1,0,
     1, 1,-1,  0,1,0,
     1,-1,-1,  0,1,0,

    // Left
    -1,-1,-1,  0,0,1,
    -1,-1, 1,  0,0,1,
    -1, 1, 1,  0,0,1,
    -1, 1,-1,  0,0,1,

    // Right
     1,-1,-1,  1,1,0,
     1, 1,-1,  1,1,0,
     1, 1, 1,  1,1,0,
     1,-1, 1,  1,1,0,

    // Top
    -1,1,-1,  1,0,1,
    -1,1, 1,  1,0,1,
     1,1, 1,  1,0,1,
     1,1,-1,  1,0,1,

    // Bottom
    -1,-1,-1,  0,1,1,
     1,-1,-1,  0,1,1,
     1,-1, 1,  0,1,1,
    -1,-1, 1,  0,1,1
};

static const GLushort cubeIndices[] = {
     0, 1, 2,  0, 2, 3,
     4, 5, 6,  4, 6, 7,
     8, 9,10,  8,10,11,
    12,13,14, 12,14,15,
    16,17,18, 16,18,19,
    20,21,22, 20,22,23
};

// ============================================================
// MAIN
// ============================================================

int main() {
    std::puts("");
    std::puts("==================================");
    std::puts(" WOODMETAL 0.4 - G8322 3D");
    std::puts(" OpenGL ES 3.2 Cube Renderer");
    std::puts("==================================");

    void* eglLib = dlopen(
        "/system/lib/libEGL.so",
        RTLD_NOW | RTLD_LOCAL
    );

    void* glLib = dlopen(
        "/system/lib/libGLESv2.so",
        RTLD_NOW | RTLD_LOCAL
    );

    if (!eglLib || !glLib) {
        std::puts("ERROR: Cannot load EGL/GLES");
        return 1;
    }

    EGLFunctions egl;

    if (!loadEGLFunctions(eglLib, egl)) {
        std::puts("ERROR: EGL loading failed");
        return 2;
    }

    EGLDisplay display =
        egl.getDisplay(nullptr);

    EGLint major = 0;
    EGLint minor = 0;

    if (!display ||
        !egl.initialize(display, &major, &minor)) {
        std::puts("ERROR: EGL initialization failed");
        return 3;
    }

    std::printf("EGL: %d.%d\n", major, minor);

    if (!egl.bindAPI(EGL_OPENGL_ES_API)) {
        std::puts("ERROR: Cannot bind GLES API");
        return 4;
    }

    // Request an ES3-compatible config with depth buffer.
    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_DEPTH_SIZE, 16,
        EGL_NONE
    };

    EGLConfig config = nullptr;
    EGLint configCount = 0;

    if (!egl.chooseConfig(
            display,
            configAttributes,
            &config,
            1,
            &configCount
        ) || configCount < 1) {
        std::puts("ERROR: No ES3 depth config");
        return 5;
    }

    const EGLint surfaceAttributes[] = {
        EGL_WIDTH, 256,
        EGL_HEIGHT, 256,
        EGL_NONE
    };

    EGLSurface surface = egl.createSurface(
        display,
        config,
        surfaceAttributes
    );

    if (!surface) {
        std::puts("ERROR: Pbuffer creation failed");
        return 6;
    }

    const EGLint contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 2,
        EGL_NONE
    };

    EGLContext context = egl.createContext(
        display,
        config,
        nullptr,
        contextAttributes
    );

    if (!context) {
        std::puts("ERROR: ES 3.2 context creation failed");
        return 7;
    }

    if (!egl.makeCurrent(
            display,
            surface,
            surface,
            context
        )) {
        std::puts("ERROR: eglMakeCurrent failed");
        return 8;
    }

    GLFunctions gl;

    if (!loadGLFunctions(glLib, gl)) {
        std::puts("ERROR: GLES function loading failed");
        return 9;
    }

    // GPU identification
    std::puts("");
    std::puts("===== GPU =====");

    std::printf(
        "Vendor: %s\n",
        gl.GetString(GL_VENDOR)
    );

    std::printf(
        "Renderer: %s\n",
        gl.GetString(GL_RENDERER)
    );

    std::printf(
        "Version: %s\n",
        gl.GetString(GL_VERSION)
    );

    std::printf(
        "GLSL: %s\n",
        gl.GetString(GL_SHADING_LANGUAGE_VERSION)
    );

    // GLSL ES 3.20
    const char* vertexShaderSource = R"(
        #version 320 es

        precision highp float;

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aColor;

        uniform mat4 uMVP;

        out vec3 vColor;

        void main() {
            gl_Position = uMVP * vec4(aPosition, 1.0);
            vColor = aColor;
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 320 es

        precision mediump float;

        in vec3 vColor;

        layout(location = 0) out vec4 outputColor;

        void main() {
            outputColor = vec4(vColor, 1.0);
        }
    )";

    std::puts("");
    std::puts("===== SHADERS =====");

    GLuint vertexShader = compileShader(
        gl,
        GL_VERTEX_SHADER,
        vertexShaderSource
    );

    GLuint fragmentShader = compileShader(
        gl,
        GL_FRAGMENT_SHADER,
        fragmentShaderSource
    );

    if (!vertexShader || !fragmentShader) {
        std::puts("Shader test FAILED");
        return 10;
    }

    std::puts("GLSL ES 3.20: SUCCESS");

    // Link program
    GLuint program = gl.CreateProgram();

    gl.AttachShader(program, vertexShader);
    gl.AttachShader(program, fragmentShader);
    gl.LinkProgram(program);

    GLint linkStatus = 0;

    gl.GetProgramiv(
        program,
        GL_LINK_STATUS,
        &linkStatus
    );

    if (!linkStatus) {
        char log[2048] = {};

        gl.GetProgramInfoLog(
            program,
            sizeof(log),
            nullptr,
            log
        );

        std::printf("Program link error:\n%s\n", log);
        return 11;
    }

    gl.DeleteShader(vertexShader);
    gl.DeleteShader(fragmentShader);

    std::puts("Shader program link: SUCCESS");

    // Create VAO, VBO and EBO
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;

    gl.GenVertexArrays(1, &vao);
    gl.GenBuffers(1, &vbo);
    gl.GenBuffers(1, &ebo);

    if (!vao || !vbo || !ebo) {
        std::puts("Buffer creation FAILED");
        return 12;
    }

    gl.BindVertexArray(vao);

    gl.BindBuffer(GL_ARRAY_BUFFER, vbo);

    gl.BufferData(
        GL_ARRAY_BUFFER,
        sizeof(cubeVertices),
        cubeVertices,
        GL_STATIC_DRAW
    );

    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    gl.BufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(cubeIndices),
        cubeIndices,
        GL_STATIC_DRAW
    );

    gl.EnableVertexAttribArray(0);

    gl.VertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        0,
        6 * sizeof(GLfloat),
        nullptr
    );

    gl.EnableVertexAttribArray(1);

    gl.VertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        0,
        6 * sizeof(GLfloat),
        reinterpret_cast<void*>(
            3 * sizeof(GLfloat)
        )
    );

    std::puts("");
    std::puts("===== GPU BUFFERS =====");
    std::printf("VAO: %u\n", vao);
    std::printf("VBO: %u\n", vbo);
    std::printf("EBO: %u\n", ebo);

    // Prepare camera and model
    Matrix4 projection = Matrix4::perspective(
        60.0f,
        1.0f,
        0.1f,
        100.0f
    );

    Matrix4 view = Matrix4::identity();

    Matrix4 translation =
        Matrix4::translation(0.0f, 0.0f, -5.0f);

    Matrix4 rotationX =
        Matrix4::rotationX(0.45f);

    Matrix4 rotationY =
        Matrix4::rotationY(0.65f);

    Matrix4 model = Matrix4::multiply(
        translation,
        Matrix4::multiply(rotationY, rotationX)
    );

    Matrix4 viewModel =
        Matrix4::multiply(view, model);

    Matrix4 mvp =
        Matrix4::multiply(projection, viewModel);

    GLint mvpLocation =
        gl.GetUniformLocation(program, "uMVP");

    if (mvpLocation < 0) {
        std::puts("ERROR: uMVP not found");
        return 13;
    }

    // Render
    std::puts("");
    std::puts("===== RENDER =====");

    gl.Viewport(0, 0, 256, 256);

    gl.Enable(GL_DEPTH_TEST);
    gl.DepthFunc(GL_LESS);

    gl.ClearColor(
        0.08f,
        0.08f,
        0.12f,
        1.0f
    );

    gl.Clear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    gl.UseProgram(program);

    gl.UniformMatrix4fv(
        mvpLocation,
        1,
        0,
        mvp.m
    );

    gl.BindVertexArray(vao);

    gl.DrawElements(
        GL_TRIANGLES,
        36,
        GL_UNSIGNED_SHORT,
        nullptr
    );

    gl.Finish();

    std::puts("glDrawElements: EXECUTED");

    // Read center pixel
    unsigned char pixel[4] = {};

    gl.ReadPixels(
        128,
        128,
        1,
        1,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixel
    );

    GLenum error = gl.GetError();

    std::printf(
        "Center pixel: R=%u G=%u B=%u A=%u\n",
        pixel[0],
        pixel[1],
        pixel[2],
        pixel[3]
    );

    std::printf("OpenGL error: 0x%X\n", error);

    bool rendered =
        error == GL_NO_ERROR &&
        (pixel[0] > 30 ||
         pixel[1] > 30 ||
         pixel[2] > 30);

    std::puts("");

    if (rendered) {
        std::puts("WOODMETAL 0.4: SUCCESS");
        std::puts("G8322 3D rendering confirmed");
    } else {
        std::puts("WOODMETAL 0.4: TEST FAILED");
    }

    // Cleanup
    gl.BindVertexArray(0);
    gl.UseProgram(0);

    gl.DeleteBuffers(1, &vbo);
    gl.DeleteBuffers(1, &ebo);
    gl.DeleteVertexArrays(1, &vao);
    gl.DeleteProgram(program);

    egl.makeCurrent(
        display,
        nullptr,
        nullptr,
        nullptr
    );

    egl.destroyContext(display, context);
    egl.destroySurface(display, surface);
    egl.terminate(display);

    dlclose(glLib);
    dlclose(eglLib);

    std::puts("");
    std::puts("WoodMetal G8322 finished.");

    return rendered ? 0 : 14;
}
