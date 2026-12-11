#include "woodmetal/dual_gles.h"

#include <cstdio>
#include <dlfcn.h>

namespace {

using Display = void*;
using Surface = void*;
using Context = void*;
using Config = void*;
using Int = int;
using Bool = unsigned int;
using Enum = unsigned int;

using GetDisplay = Display (*)(void*);
using Initialize = Bool (*)(Display, Int*, Int*);
using BindAPI = Bool (*)(Enum);
using ChooseConfig = Bool (*)(Display, const Int*, Config*, Int, Int*);
using CreatePbuffer = Surface (*)(Display, Config, const Int*);
using CreateContext = Context (*)(Display, Config, Context, const Int*);
using MakeCurrent = Bool (*)(Display, Surface, Surface, Context);
using DestroyContext = Bool (*)(Display, Context);
using DestroySurface = Bool (*)(Display, Surface);
using Terminate = Bool (*)(Display);
using GetProcAddress = void* (*)(const char*);

GetDisplay eglGetDisplay = nullptr;
Initialize eglInitialize = nullptr;
BindAPI eglBindAPI = nullptr;
ChooseConfig eglChooseConfig = nullptr;
CreatePbuffer eglCreatePbufferSurface = nullptr;
CreateContext eglCreateContext = nullptr;
MakeCurrent eglMakeCurrent = nullptr;
DestroyContext eglDestroyContext = nullptr;
DestroySurface eglDestroySurface = nullptr;
Terminate eglTerminate = nullptr;
GetProcAddress eglGetProcAddress = nullptr;

template<typename T>
bool loadSymbol(void* lib, const char* name, T& output) {
    output = reinterpret_cast<T>(dlsym(lib, name));
    return output != nullptr;
}

constexpr Int EGL_NONE = 0x3038;
constexpr Int EGL_SURFACE_TYPE = 0x3033;
constexpr Int EGL_PBUFFER_BIT = 0x0001;
constexpr Int EGL_RENDERABLE_TYPE = 0x3040;
constexpr Int EGL_ES2_BIT = 0x0004;
constexpr Int EGL_ES3_BIT = 0x0040;
constexpr Int EGL_RED_SIZE = 0x3024;
constexpr Int EGL_GREEN_SIZE = 0x3023;
constexpr Int EGL_BLUE_SIZE = 0x3022;
constexpr Int EGL_ALPHA_SIZE = 0x3021;
constexpr Int EGL_WIDTH = 0x3057;
constexpr Int EGL_HEIGHT = 0x3056;
constexpr Int EGL_CONTEXT_CLIENT_VERSION = 0x3098;
constexpr Enum EGL_OPENGL_ES_API = 0x30A0;

constexpr unsigned int GL_VERSION = 0x1F02;
constexpr unsigned int GL_RENDERER = 0x1F01;
constexpr unsigned int GL_VENDOR = 0x1F00;
constexpr unsigned int GL_COLOR_BUFFER_BIT = 0x00004000;

using GLGetString = const unsigned char* (*)(unsigned int);
using GLClearColor = void (*)(float, float, float, float);
using GLClear = void (*)(unsigned int);
using GLGetError = unsigned int (*)();

}

namespace WoodMetal {

bool DualGLES::initialize(int version) {
    shutdown();

    if (version != 2 && version != 3) {
        printf("Versao GLES invalida\n");
        return false;
    }

    selectedVersion = version;

    eglLib = dlopen("/system/lib/libEGL.so", RTLD_NOW);
    glLib = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);

    if (!eglLib || !glLib) {
        printf("Falha ao abrir bibliotecas Android\n");
        shutdown();
        return false;
    }

    bool loaded =
        loadSymbol(eglLib, "eglGetDisplay", eglGetDisplay) &&
        loadSymbol(eglLib, "eglInitialize", eglInitialize) &&
        loadSymbol(eglLib, "eglBindAPI", eglBindAPI) &&
        loadSymbol(eglLib, "eglChooseConfig", eglChooseConfig) &&
        loadSymbol(eglLib, "eglCreatePbufferSurface", eglCreatePbufferSurface) &&
        loadSymbol(eglLib, "eglCreateContext", eglCreateContext) &&
        loadSymbol(eglLib, "eglMakeCurrent", eglMakeCurrent) &&
        loadSymbol(eglLib, "eglDestroyContext", eglDestroyContext) &&
        loadSymbol(eglLib, "eglDestroySurface", eglDestroySurface) &&
        loadSymbol(eglLib, "eglTerminate", eglTerminate) &&
        loadSymbol(eglLib, "eglGetProcAddress", eglGetProcAddress);

    if (!loaded) {
        printf("Falha ao carregar EGL\n");
        shutdown();
        return false;
    }

    display = eglGetDisplay(nullptr);

    Int major = 0;
    Int minor = 0;

    if (!display || !eglInitialize(display, &major, &minor)) {
        printf("eglInitialize falhou\n");
        shutdown();
        return false;
    }

    printf("EGL: %d.%d\n", major, minor);

    if (!eglBindAPI(EGL_OPENGL_ES_API)) {
        printf("eglBindAPI falhou\n");
        shutdown();
        return false;
    }

    Int renderable = version == 2 ? EGL_ES2_BIT : EGL_ES3_BIT;

    const Int configAttributes[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, renderable,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };

    Config config = nullptr;
    Int count = 0;

    if (!eglChooseConfig(display, configAttributes,
                         &config, 1, &count) || count < 1) {
        printf("Nenhuma configuracao EGL compativel\n");
        shutdown();
        return false;
    }

    const Int surfaceAttributes[] = {
        EGL_WIDTH, 256,
        EGL_HEIGHT, 256,
        EGL_NONE
    };

    surface = eglCreatePbufferSurface(
        display, config, surfaceAttributes
    );

    const Int contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, version,
        EGL_NONE
    };

    context = eglCreateContext(
        display, config, nullptr, contextAttributes
    );

    if (!surface || !context ||
        !eglMakeCurrent(display, surface, surface, context)) {
        printf("Falha ao criar contexto GLES %d\n", version);
        shutdown();
        return false;
    }

    auto getProc = [&](const char* name) -> void* {
        void* p = eglGetProcAddress(name);
        if (!p) p = dlsym(glLib, name);
        return p;
    };

    getStringProc = getProc("glGetString");
    clearColorProc = getProc("glClearColor");
    clearProc = getProc("glClear");
    getErrorProc = getProc("glGetError");

    if (!getStringProc || !clearColorProc ||
        !clearProc || !getErrorProc) {
        printf("Funcoes OpenGL ausentes\n");
        shutdown();
        return false;
    }

    auto getString = reinterpret_cast<GLGetString>(getStringProc);

    gpuName = reinterpret_cast<const char*>(
        getString(GL_RENDERER)
    );

    glVersion = reinterpret_cast<const char*>(
        getString(GL_VERSION)
    );

    gpuVendor = reinterpret_cast<const char*>(
        getString(GL_VENDOR)
    );

    ready = true;

    printf("GLES solicitado: %d\n", version);
    printf("GPU: %s\n", gpuName);
    printf("OpenGL: %s\n", glVersion);
    printf("Vendor: %s\n", gpuVendor);

    return true;
}

bool DualGLES::testGPU() {
    if (!ready) return false;

    auto clearColor =
        reinterpret_cast<GLClearColor>(clearColorProc);
    auto clear =
        reinterpret_cast<GLClear>(clearProc);
    auto getError =
        reinterpret_cast<GLGetError>(getErrorProc);

    clearColor(0.0f, 0.0f, 0.0f, 1.0f);
    clear(GL_COLOR_BUFFER_BIT);

    unsigned int error = getError();

    printf("GPU clear: %s\n",
           error == 0 ? "SUCCESS" : "FAILED");
    printf("GL error: 0x%x\n", error);

    return error == 0;
}

void DualGLES::shutdown() {
    if (display && eglMakeCurrent) {
        eglMakeCurrent(display, nullptr, nullptr, nullptr);
    }

    if (display && context && eglDestroyContext)
        eglDestroyContext(display, context);

    if (display && surface && eglDestroySurface)
        eglDestroySurface(display, surface);

    if (display && eglTerminate)
        eglTerminate(display);

    context = nullptr;
    surface = nullptr;
    display = nullptr;
    ready = false;

    if (glLib) dlclose(glLib);
    if (eglLib) dlclose(eglLib);

    glLib = nullptr;
    eglLib = nullptr;
}

const char* DualGLES::renderer() { return gpuName; }
const char* DualGLES::versionString() { return glVersion; }
const char* DualGLES::vendor() { return gpuVendor; }

}
