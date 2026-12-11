#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>

// EGL types
using EGLBoolean = unsigned int;
using EGLint = int;
using EGLenum = unsigned int;
using EGLDisplay = void*;
using EGLConfig = void*;
using EGLSurface = void*;
using EGLContext = void*;

// EGL constants
#define EGL_FALSE 0
#define EGL_TRUE 1
#define EGL_NONE 0x3038
#define EGL_DEFAULT_DISPLAY 0
#define EGL_OPENGL_ES_API 0x30A0

#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES2_BIT 0x0004
#define EGL_OPENGL_ES3_BIT 0x0040

#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056

#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_CONTEXT_MINOR_VERSION 0x30FB

// GL constants
#define GL_VENDOR 0x1F00
#define GL_RENDERER 0x1F01
#define GL_VERSION 0x1F02
#define GL_SHADING_LANGUAGE_VERSION 0x8B8C
#define GL_EXTENSIONS 0x1F03

// EGL function types
using PFN_eglGetDisplay =
    EGLDisplay (*)(void*);

using PFN_eglInitialize =
    EGLBoolean (*)(EGLDisplay, EGLint*, EGLint*);

using PFN_eglBindAPI =
    EGLBoolean (*)(EGLenum);

using PFN_eglChooseConfig =
    EGLBoolean (*)(EGLDisplay,
                   const EGLint*,
                   EGLConfig*,
                   EGLint,
                   EGLint*);

using PFN_eglCreatePbufferSurface =
    EGLSurface (*)(EGLDisplay,
                   EGLConfig,
                   const EGLint*);

using PFN_eglCreateContext =
    EGLContext (*)(EGLDisplay,
                   EGLConfig,
                   EGLContext,
                   const EGLint*);

using PFN_eglMakeCurrent =
    EGLBoolean (*)(EGLDisplay,
                   EGLSurface,
                   EGLSurface,
                   EGLContext);

using PFN_eglDestroyContext =
    EGLBoolean (*)(EGLDisplay, EGLContext);

using PFN_eglDestroySurface =
    EGLBoolean (*)(EGLDisplay, EGLSurface);

using PFN_eglTerminate =
    EGLBoolean (*)(EGLDisplay);

using PFN_eglGetError =
    EGLint (*)();

using PFN_glGetString =
    const unsigned char* (*)(unsigned int);

struct EGLFunctions {
    PFN_eglGetDisplay getDisplay = nullptr;
    PFN_eglInitialize initialize = nullptr;
    PFN_eglBindAPI bindAPI = nullptr;
    PFN_eglChooseConfig chooseConfig = nullptr;
    PFN_eglCreatePbufferSurface createPbufferSurface = nullptr;
    PFN_eglCreateContext createContext = nullptr;
    PFN_eglMakeCurrent makeCurrent = nullptr;
    PFN_eglDestroyContext destroyContext = nullptr;
    PFN_eglDestroySurface destroySurface = nullptr;
    PFN_eglTerminate terminate = nullptr;
    PFN_eglGetError getError = nullptr;
};

static bool loadSymbol(
    void* library,
    const char* name,
    void** output
) {
    *output = dlsym(library, name);

    if (!*output) {
        std::printf("Missing symbol: %s\n", name);
        return false;
    }

    return true;
}

static bool loadEGL(
    void* library,
    EGLFunctions& f
) {
    bool ok = true;

#define LOAD_EGL(member, symbol) \
    ok &= loadSymbol(library, symbol, \
        reinterpret_cast<void**>(&f.member))

    LOAD_EGL(getDisplay, "eglGetDisplay");
    LOAD_EGL(initialize, "eglInitialize");
    LOAD_EGL(bindAPI, "eglBindAPI");
    LOAD_EGL(chooseConfig, "eglChooseConfig");
    LOAD_EGL(createPbufferSurface, "eglCreatePbufferSurface");
    LOAD_EGL(createContext, "eglCreateContext");
    LOAD_EGL(makeCurrent, "eglMakeCurrent");
    LOAD_EGL(destroyContext, "eglDestroyContext");
    LOAD_EGL(destroySurface, "eglDestroySurface");
    LOAD_EGL(terminate, "eglTerminate");
    LOAD_EGL(getError, "eglGetError");

#undef LOAD_EGL

    return ok;
}

static void printGLString(
    PFN_glGetString getString,
    unsigned int name,
    const char* label
) {
    const unsigned char* value = getString(name);

    std::printf(
        "%s: %s\n",
        label,
        value
            ? reinterpret_cast<const char*>(value)
            : "Unavailable"
    );
}

int main() {
    std::puts("================================");
    std::puts(" WoodMetal G8322 GLES Test");
    std::puts("================================");

    // Load Android EGL and GLES libraries
    void* eglLibrary = dlopen(
        "/system/lib/libEGL.so",
        RTLD_NOW | RTLD_LOCAL
    );

    void* glesLibrary = dlopen(
        "/system/lib/libGLESv2.so",
        RTLD_NOW | RTLD_LOCAL
    );

    if (!eglLibrary || !glesLibrary) {
        std::puts("ERROR: Cannot load Android EGL/GLES");

        if (eglLibrary)
            dlclose(eglLibrary);

        if (glesLibrary)
            dlclose(glesLibrary);

        return 1;
    }

    EGLFunctions egl;

    if (!loadEGL(eglLibrary, egl)) {
        std::puts("ERROR: EGL function loading failed");
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 2;
    }

    PFN_glGetString glGetString =
        reinterpret_cast<PFN_glGetString>(
            dlsym(glesLibrary, "glGetString")
        );

    if (!glGetString) {
        std::puts("ERROR: glGetString unavailable");
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 3;
    }

    // Obtain EGL display
    EGLDisplay display =
        egl.getDisplay(
            reinterpret_cast<void*>(EGL_DEFAULT_DISPLAY)
        );

    if (!display) {
        std::printf(
            "ERROR: eglGetDisplay: 0x%04X\n",
            egl.getError()
        );

        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 4;
    }

    // Initialize EGL
    EGLint eglMajor = 0;
    EGLint eglMinor = 0;

    if (!egl.initialize(
            display,
            &eglMajor,
            &eglMinor
        )) {
        std::printf(
            "ERROR: eglInitialize: 0x%04X\n",
            egl.getError()
        );

        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 5;
    }

    std::printf(
        "EGL Version: %d.%d\n",
        eglMajor,
        eglMinor
    );

    // Bind OpenGL ES
    if (!egl.bindAPI(EGL_OPENGL_ES_API)) {
        std::printf(
            "ERROR: eglBindAPI: 0x%04X\n",
            egl.getError()
        );

        egl.terminate(display);
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 6;
    }

    // Request an ES3-capable EGL config.
    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE,
        EGL_PBUFFER_BIT,

        EGL_RENDERABLE_TYPE,
        EGL_OPENGL_ES3_BIT,

        EGL_NONE
    };

    EGLConfig config = nullptr;
    EGLint configCount = 0;

    EGLBoolean configOK = egl.chooseConfig(
        display,
        configAttributes,
        &config,
        1,
        &configCount
    );

    if (!configOK || configCount < 1) {
        std::puts(
            "ES3 config unavailable; trying ES2 config..."
        );

        const EGLint fallbackAttributes[] = {
            EGL_SURFACE_TYPE,
            EGL_PBUFFER_BIT,

            EGL_RENDERABLE_TYPE,
            EGL_OPENGL_ES2_BIT,

            EGL_NONE
        };

        configCount = 0;

        configOK = egl.chooseConfig(
            display,
            fallbackAttributes,
            &config,
            1,
            &configCount
        );

        if (!configOK || configCount < 1) {
            std::puts("ERROR: No compatible EGL config");

            egl.terminate(display);
            dlclose(glesLibrary);
            dlclose(eglLibrary);
            return 7;
        }
    }

    // Create offscreen surface
    const EGLint surfaceAttributes[] = {
        EGL_WIDTH, 64,
        EGL_HEIGHT, 64,
        EGL_NONE
    };

    EGLSurface surface =
        egl.createPbufferSurface(
            display,
            config,
            surfaceAttributes
        );

    if (!surface) {
        std::printf(
            "ERROR: eglCreatePbufferSurface: 0x%04X\n",
            egl.getError()
        );

        egl.terminate(display);
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 8;
    }

    // Request ES 3.2 first.
    // EGL_CONTEXT_MINOR_VERSION is used with ES 3 contexts
    // when supported by the EGL implementation.
    const EGLint context32Attributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 2,
        EGL_NONE
    };

    EGLContext context =
        egl.createContext(
            display,
            config,
            nullptr,
            context32Attributes
        );

    if (!context) {
        std::puts(
            "ES 3.2 context request failed; trying ES 3.0..."
        );

        const EGLint context3Attributes[] = {
            EGL_CONTEXT_CLIENT_VERSION, 3,
            EGL_NONE
        };

        context = egl.createContext(
            display,
            config,
            nullptr,
            context3Attributes
        );
    }

    if (!context) {
        std::puts(
            "ES 3 context unavailable; trying ES 2.0..."
        );

        const EGLint context2Attributes[] = {
            EGL_CONTEXT_CLIENT_VERSION, 2,
            EGL_NONE
        };

        context = egl.createContext(
            display,
            config,
            nullptr,
            context2Attributes
        );
    }

    if (!context) {
        std::printf(
            "ERROR: eglCreateContext: 0x%04X\n",
            egl.getError()
        );

        egl.destroySurface(display, surface);
        egl.terminate(display);

        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 9;
    }

    // Activate context
    if (!egl.makeCurrent(
            display,
            surface,
            surface,
            context
        )) {
        std::printf(
            "ERROR: eglMakeCurrent: 0x%04X\n",
            egl.getError()
        );

        egl.destroyContext(display, context);
        egl.destroySurface(display, surface);
        egl.terminate(display);

        dlclose(glesLibrary);
        dlclose(eglLibrary);
        return 10;
    }

    std::puts("");
    std::puts("===== GPU INFORMATION =====");

    printGLString(glGetString, GL_VENDOR, "Vendor");
    printGLString(glGetString, GL_RENDERER, "Renderer");
    printGLString(glGetString, GL_VERSION, "OpenGL ES");
    printGLString(
        glGetString,
        GL_SHADING_LANGUAGE_VERSION,
        "GLSL"
    );

    std::puts("");
    std::puts("===== GE8322 DETECTION =====");

    const unsigned char* renderer =
        glGetString(GL_RENDERER);

    const unsigned char* version =
        glGetString(GL_VERSION);

    bool isPowerVR = false;
    bool isGE8322 = false;
    bool isGLES32 = false;

    if (renderer) {
        const char* r =
            reinterpret_cast<const char*>(renderer);

        isPowerVR =
            std::strstr(r, "PowerVR") != nullptr;

        isGE8322 =
            std::strstr(r, "GE8322") != nullptr;
    }

    if (version) {
        const char* v =
            reinterpret_cast<const char*>(version);

        isGLES32 =
            std::strstr(v, "OpenGL ES 3.2") != nullptr;
    }

    std::printf(
        "PowerVR detected: %s\n",
        isPowerVR ? "YES" : "NO"
    );

    std::printf(
        "GE8322 detected: %s\n",
        isGE8322 ? "YES" : "NO"
    );

    std::printf(
        "OpenGL ES 3.2: %s\n",
        isGLES32 ? "YES" : "NO"
    );

    std::puts("");
    std::puts("===== RESULT =====");

    if (isPowerVR && isGE8322 && isGLES32) {
        std::puts(
            "WoodMetal G8322: GLES 3.2 CONTEXT CONFIRMED"
        );
    } else if (isPowerVR && isGE8322) {
        std::puts(
            "WoodMetal G8322: GPU CONFIRMED, ES 3.2 NOT CONFIRMED"
        );
    } else {
        std::puts(
            "WoodMetal: GPU PROFILE NOT CONFIRMED"
        );
    }

    // Release EGL resources
    egl.makeCurrent(
        display,
        nullptr,
        nullptr,
        nullptr
    );

    egl.destroyContext(display, context);
    egl.destroySurface(display, surface);
    egl.terminate(display);

    dlclose(glesLibrary);
    dlclose(eglLibrary);

    std::puts("");
    std::puts("WoodMetal G8322 test finished.");

    return 0;
}
