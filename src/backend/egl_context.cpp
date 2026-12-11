#include "woodmetal/backend/egl_context.h"

#include <dlfcn.h>
#include <cstdio>

namespace woodmetal {

using EGLDisplay = void*;
using EGLConfig = void*;
using EGLSurface = void*;
using EGLContext = void*;
using EGLBoolean = unsigned int;
using EGLint = int;
using EGLenum = unsigned int;

#define EGL_NONE 0x3038
#define EGL_RED_SIZE 0x3024
#define EGL_GREEN_SIZE 0x3023
#define EGL_BLUE_SIZE 0x3022
#define EGL_ALPHA_SIZE 0x3021
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES2_BIT 0x0004
#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_OPENGL_ES_API 0x30A0
#define EGL_VENDOR 0x3053
#define EGL_VERSION 0x3054

struct EGLContextBackend::Impl {
    void* eglLib = nullptr;
    void* glesLib = nullptr;

    EGLDisplay display = nullptr;
    EGLSurface surface = nullptr;
    EGLContext context = nullptr;

    EGLDisplay (*getDisplay)(void*) = nullptr;
    EGLBoolean (*initialize)(EGLDisplay, EGLint*, EGLint*) = nullptr;
    EGLBoolean (*chooseConfig)(EGLDisplay, const EGLint*, EGLConfig*, EGLint, EGLint*) = nullptr;
    EGLBoolean (*bindAPI)(EGLenum) = nullptr;
    EGLSurface (*createPbuffer)(EGLDisplay, EGLConfig, const EGLint*) = nullptr;
    EGLContext (*createContext)(EGLDisplay, EGLConfig, EGLContext, const EGLint*) = nullptr;
    EGLBoolean (*makeCurrent)(EGLDisplay, EGLSurface, EGLSurface, EGLContext) = nullptr;
    const char* (*queryString)(EGLDisplay, EGLint) = nullptr;
    EGLBoolean (*destroyContext)(EGLDisplay, EGLContext) = nullptr;
    EGLBoolean (*destroySurface)(EGLDisplay, EGLSurface) = nullptr;
    EGLBoolean (*terminate)(EGLDisplay) = nullptr;
    EGLint (*getError)() = nullptr;

    const unsigned char* (*glGetString)(unsigned int) = nullptr;
    void (*glClearColor)(float, float, float, float) = nullptr;
    void (*glClear)(unsigned int) = nullptr;
    void (*glFinish)() = nullptr;
    unsigned int (*glGetError)() = nullptr;

    bool ready = false;
};

EGLContextBackend::EGLContextBackend() : impl(new Impl()) {}

EGLContextBackend::~EGLContextBackend() {
    shutdown();
    delete impl;
}

bool EGLContextBackend::initialize(int width, int height) {
    if (impl->ready) return true;

    // Android's public EGL loader selects the installed vendor driver.
    impl->eglLib = dlopen("/system/lib/libEGL.so", RTLD_NOW);
    impl->glesLib = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);

    if (!impl->eglLib || !impl->glesLib) {
        std::printf("Could not load Android EGL/GLES libraries.\n");
        return false;
    }

#define LOAD_EGL(name, symbol) \
    impl->name = reinterpret_cast<decltype(impl->name)>(dlsym(impl->eglLib, symbol))

    LOAD_EGL(getDisplay, "eglGetDisplay");
    LOAD_EGL(initialize, "eglInitialize");
    LOAD_EGL(chooseConfig, "eglChooseConfig");
    LOAD_EGL(bindAPI, "eglBindAPI");
    LOAD_EGL(createPbuffer, "eglCreatePbufferSurface");
    LOAD_EGL(createContext, "eglCreateContext");
    LOAD_EGL(makeCurrent, "eglMakeCurrent");
    LOAD_EGL(queryString, "eglQueryString");
    LOAD_EGL(destroyContext, "eglDestroyContext");
    LOAD_EGL(destroySurface, "eglDestroySurface");
    LOAD_EGL(terminate, "eglTerminate");
    LOAD_EGL(getError, "eglGetError");

#define LOAD_GL(name, symbol) \
    impl->name = reinterpret_cast<decltype(impl->name)>(dlsym(impl->glesLib, symbol))

    LOAD_GL(glGetString, "glGetString");
    LOAD_GL(glClearColor, "glClearColor");
    LOAD_GL(glClear, "glClear");
    LOAD_GL(glFinish, "glFinish");
    LOAD_GL(glGetError, "glGetError");

    if (!impl->getDisplay || !impl->initialize ||
        !impl->chooseConfig || !impl->createContext ||
        !impl->makeCurrent || !impl->glGetString ||
        !impl->glClear || !impl->glClearColor) {
        std::printf("Missing EGL/GLES function.\n");
        shutdown();
        return false;
    }

    impl->display = impl->getDisplay(nullptr);

    EGLint major = 0, minor = 0;
    if (!impl->display ||
        !impl->initialize(impl->display, &major, &minor)) {
        std::printf("eglInitialize failed.\n");
        shutdown();
        return false;
    }

    std::printf("EGL initialized: %d.%d\n", major, minor);

    if (impl->bindAPI && !impl->bindAPI(EGL_OPENGL_ES_API)) {
        std::printf("eglBindAPI failed.\n");
        shutdown();
        return false;
    }

    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_NONE
    };

    EGLConfig config = nullptr;
    EGLint count = 0;

    if (!impl->chooseConfig(impl->display, configAttributes,
                            &config, 1, &count) || count < 1) {
        std::printf("No suitable EGL config.\n");
        shutdown();
        return false;
    }

    const EGLint surfaceAttributes[] = {
        EGL_WIDTH, width,
        EGL_HEIGHT, height,
        EGL_NONE
    };

    impl->surface = impl->createPbuffer(
        impl->display, config, surfaceAttributes);

    const EGLint contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };

    impl->context = impl->createContext(
        impl->display, config, nullptr, contextAttributes);

    if (!impl->surface || !impl->context ||
        !impl->makeCurrent(impl->display, impl->surface,
                           impl->surface, impl->context)) {
        std::printf("Could not create current EGL context.\n");
        shutdown();
        return false;
    }

    impl->ready = true;
    return true;
}

void EGLContextBackend::shutdown() {
    if (!impl) return;

    if (impl->display && impl->makeCurrent)
        impl->makeCurrent(impl->display, nullptr, nullptr, nullptr);

    if (impl->display && impl->context && impl->destroyContext)
        impl->destroyContext(impl->display, impl->context);

    if (impl->display && impl->surface && impl->destroySurface)
        impl->destroySurface(impl->display, impl->surface);

    if (impl->display && impl->terminate)
        impl->terminate(impl->display);

    impl->context = nullptr;
    impl->surface = nullptr;
    impl->display = nullptr;
    impl->ready = false;

    if (impl->glesLib) dlclose(impl->glesLib);
    if (impl->eglLib) dlclose(impl->eglLib);

    impl->glesLib = nullptr;
    impl->eglLib = nullptr;
}

bool EGLContextBackend::isInitialized() const {
    return impl->ready;
}

std::string EGLContextBackend::getVendor() const {
    if (!impl->ready || !impl->queryString) return {};
    const char* s = impl->queryString(impl->display, EGL_VENDOR);
    return s ? s : "";
}

std::string EGLContextBackend::getVersion() const {
    if (!impl->ready || !impl->queryString) return {};
    const char* s = impl->queryString(impl->display, EGL_VERSION);
    return s ? s : "";
}

std::string EGLContextBackend::getRenderer() const {
    if (!impl->ready || !impl->glGetString) return {};
    const char* s = reinterpret_cast<const char*>(
        impl->glGetString(0x1F01));
    return s ? s : "";
}

bool EGLContextBackend::clear(float r, float g, float b, float a) {
    if (!impl->ready) return false;

    impl->glClearColor(r, g, b, a);
    impl->glClear(0x00004000);
    if (impl->glFinish) impl->glFinish();

    return !impl->glGetError || impl->glGetError() == 0;
}

}
