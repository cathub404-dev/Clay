#include "woodmetal/gpu.h"

#include <cstdio>
#include <cstring>
#include <dlfcn.h>

namespace {

using EGLint = int;
using EGLBoolean = unsigned int;
using EGLDisplay = void*;
using EGLConfig = void*;
using EGLSurface = void*;
using EGLContext = void*;
using EGLNativeDisplayType = void*;
using GLuint = unsigned int;
using GLint = int;
using GLenum = unsigned int;
using GLsizei = int;
using GLsizeiptr = long;
using GLfloat = float;
using GLchar = char;
using GLboolean = unsigned char;

#define EGL_NONE 0x3038
#define EGL_DEFAULT_DISPLAY ((EGLNativeDisplayType)0)
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_RENDERABLE_TYPE 0x3040
#define EGL_OPENGL_ES3_BIT 0x0040
#define EGL_RED_SIZE 0x3024
#define EGL_GREEN_SIZE 0x3023
#define EGL_BLUE_SIZE 0x3022
#define EGL_ALPHA_SIZE 0x3021
#define EGL_DEPTH_SIZE 0x3025
#define EGL_WIDTH 0x3057
#define EGL_HEIGHT 0x3056
#define EGL_CONTEXT_CLIENT_VERSION 0x3098
#define EGL_OPENGL_ES_API 0x30A0

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E4
#define GL_FLOAT 0x1406
#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_TRIANGLES 0x0004
#define GL_TRIANGLE_FAN 0x0006
#define GL_RENDERER 0x1F01
#define GL_VERSION 0x1F02
#define GL_VENDOR 0x1F00
#define GL_NO_ERROR 0

struct EGLFunctions {
    EGLDisplay (*getDisplay)(EGLNativeDisplayType);
    EGLBoolean (*initialize)(EGLDisplay,EGLint*,EGLint*);
    EGLBoolean (*chooseConfig)(EGLDisplay,const EGLint*,EGLConfig*,EGLint,EGLint*);
    EGLSurface (*createPbuffer)(EGLDisplay,EGLConfig,const EGLint*);
    EGLContext (*createContext)(EGLDisplay,EGLConfig,EGLContext,const EGLint*);
    EGLBoolean (*makeCurrent)(EGLDisplay,EGLSurface,EGLSurface,EGLContext);
    EGLBoolean (*bindAPI)(unsigned int);
    EGLBoolean (*destroySurface)(EGLDisplay,EGLSurface);
    EGLBoolean (*destroyContext)(EGLDisplay,EGLContext);
    EGLBoolean (*terminate)(EGLDisplay);
    void* (*getProcAddress)(const char*);
};

static EGLFunctions egl;

#define GLPROC(name, ret, args) \
    using name##Type = ret (*) args; \
    name##Type name = nullptr

GLPROC(glGetString, const unsigned char*, (GLenum));
GLPROC(glGetError, GLenum, ());
GLPROC(glCreateShader, GLuint, (GLenum));
GLPROC(glShaderSource, void, (GLuint,GLsizei,const GLchar* const*,const GLint*));
GLPROC(glCompileShader, void, (GLuint));
GLPROC(glGetShaderiv, void, (GLuint,GLenum,GLint*));
GLPROC(glDeleteShader, void, (GLuint));
GLPROC(glCreateProgram, GLuint, ());
GLPROC(glAttachShader, void, (GLuint,GLuint));
GLPROC(glLinkProgram, void, (GLuint));
GLPROC(glGetProgramiv, void, (GLuint,GLenum,GLint*));
GLPROC(glUseProgram, void, (GLuint));
GLPROC(glDeleteProgram, void, (GLuint));
GLPROC(glGenBuffers, void, (GLsizei,GLuint*));
GLPROC(glBindBuffer, void, (GLenum,GLuint));
GLPROC(glBufferData, void, (GLenum,GLsizeiptr,const void*,GLenum));
GLPROC(glDeleteBuffers, void, (GLsizei,const GLuint*));
GLPROC(glGetAttribLocation, GLint, (GLuint,const GLchar*));
GLPROC(glEnableVertexAttribArray, void, (GLuint));
GLPROC(glVertexAttribPointer, void, (GLuint,GLint,GLenum,GLboolean,GLsizei,const void*));
GLPROC(glViewport, void, (GLint,GLint,GLsizei,GLsizei));
GLPROC(glClearColor, void, (GLfloat,GLfloat,GLfloat,GLfloat));
GLPROC(glClear, void, (GLenum));
GLPROC(glDrawArrays, void, (GLenum,GLint,GLsizei));
GLPROC(glFinish, void, ());

template<typename T>
bool load(T& function, void* library, const char* name) {
    function = reinterpret_cast<T>(egl.getProcAddress(name));
    if (!function && library)
        function = reinterpret_cast<T>(dlsym(library,name));
    return function != nullptr;
}

bool loadGL(void* library) {
    bool ok = true;
    #define LOAD(n) ok = load(n,library,#n) && ok
    LOAD(glGetString);
    LOAD(glGetError);
    LOAD(glCreateShader);
    LOAD(glShaderSource);
    LOAD(glCompileShader);
    LOAD(glGetShaderiv);
    LOAD(glDeleteShader);
    LOAD(glCreateProgram);
    LOAD(glAttachShader);
    LOAD(glLinkProgram);
    LOAD(glGetProgramiv);
    LOAD(glUseProgram);
    LOAD(glDeleteProgram);
    LOAD(glGenBuffers);
    LOAD(glBindBuffer);
    LOAD(glBufferData);
    LOAD(glDeleteBuffers);
    LOAD(glGetAttribLocation);
    LOAD(glEnableVertexAttribArray);
    LOAD(glVertexAttribPointer);
    LOAD(glViewport);
    LOAD(glClearColor);
    LOAD(glClear);
    LOAD(glDrawArrays);
    LOAD(glFinish);
    #undef LOAD
    return ok;
}

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader,1,&source,nullptr);
    glCompileShader(shader);
    GLint status = 0;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&status);
    if (!status) {
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

}

namespace WoodMetal {

bool GPU::initialize() {
    eglLibrary = dlopen("/system/lib/libEGL.so",RTLD_NOW);
    glesLibrary = dlopen("/system/lib/libGLESv2.so",RTLD_NOW);

    if (!eglLibrary || !glesLibrary) {
        printf("Erro ao carregar EGL/GLES.\n");
        return false;
    }

    #define EGLLOAD(field,name) \
        egl.field = reinterpret_cast<decltype(egl.field)>(dlsym(eglLibrary,name)); \
        if (!egl.field) return false

    EGLLOAD(getDisplay,"eglGetDisplay");
    EGLLOAD(initialize,"eglInitialize");
    EGLLOAD(chooseConfig,"eglChooseConfig");
    EGLLOAD(createPbuffer,"eglCreatePbufferSurface");
    EGLLOAD(createContext,"eglCreateContext");
    EGLLOAD(makeCurrent,"eglMakeCurrent");
    EGLLOAD(bindAPI,"eglBindAPI");
    EGLLOAD(destroySurface,"eglDestroySurface");
    EGLLOAD(destroyContext,"eglDestroyContext");
    EGLLOAD(terminate,"eglTerminate");
    EGLLOAD(getProcAddress,"eglGetProcAddress");

    #undef EGLLOAD

    EGLint major=0, minor=0;
    EGLDisplay d = egl.getDisplay(EGL_DEFAULT_DISPLAY);
    display = d;

    if (!d || !egl.initialize(d,&major,&minor)) {
        printf("Falha EGL initialize.\n");
        return false;
    }

    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,
        EGL_GREEN_SIZE,8,
        EGL_BLUE_SIZE,8,
        EGL_ALPHA_SIZE,8,
        EGL_DEPTH_SIZE,16,
        EGL_NONE
    };

    EGLConfig config = nullptr;
    EGLint count = 0;

    if (!egl.chooseConfig(d,configAttributes,&config,1,&count) || count < 1) {
        printf("Nenhuma configuracao EGL ES3 encontrada.\n");
        return false;
    }

    const EGLint surfaceAttributes[] = {
        EGL_WIDTH,256,EGL_HEIGHT,256,EGL_NONE
    };

    surface = egl.createPbuffer(d,config,surfaceAttributes);
    if (!surface) return false;

    const EGLint contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE
    };

    context = egl.createContext(d,config,nullptr,contextAttributes);
    if (!context) return false;

    if (!egl.bindAPI(EGL_OPENGL_ES_API)) return false;
    if (!egl.makeCurrent(d,surface,surface,context)) return false;

    if (!loadGL(glesLibrary)) {
        printf("Falha ao carregar funcoes GLES.\n");
        return false;
    }

    gpuVendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    gpuRenderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    gpuVersion = reinterpret_cast<const char*>(glGetString(GL_VERSION));

    if (!gpuRenderer || !gpuVersion) return false;

    printf("EGL %d.%d\n",major,minor);
    printf("GPU: %s\n",gpuRenderer);
    printf("OpenGL: %s\n",gpuVersion);
    printf("Vendor: %s\n",gpuVendor);

    ready = true;
    return true;
}


// Inicializa o WoodMetal usando o contexto GLES que já está ativo.
// Não cria, troca ou destrói qualquer contexto EGL.
bool GPU::initializeExternal() {
    if (ready)
        return true;

    eglLibrary = dlopen("/system/lib/libEGL.so", RTLD_NOW);
    glesLibrary = dlopen("/system/lib/libGLESv2.so", RTLD_NOW);

    if (!eglLibrary || !glesLibrary) {
        printf("[WoodMetal] Falha ao carregar bibliotecas EGL/GLES.\n");
        if (glesLibrary) dlclose(glesLibrary);
        if (eglLibrary) dlclose(eglLibrary);
        glesLibrary = nullptr;
        eglLibrary = nullptr;
        return false;
    }

    egl.getProcAddress =
        reinterpret_cast<decltype(egl.getProcAddress)>(
            dlsym(eglLibrary, "eglGetProcAddress")
        );

    if (!egl.getProcAddress || !loadGL(glesLibrary)) {
        printf("[WoodMetal] Falha ao carregar funções GLES.\n");
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        glesLibrary = nullptr;
        eglLibrary = nullptr;
        return false;
    }

    gpuVendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    gpuRenderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    gpuVersion = reinterpret_cast<const char*>(glGetString(GL_VERSION));

    if (!gpuRenderer || !gpuVersion) {
        printf("[WoodMetal] Nenhum contexto GLES atual encontrado.\n");
        dlclose(glesLibrary);
        dlclose(eglLibrary);
        glesLibrary = nullptr;
        eglLibrary = nullptr;
        return false;
    }

    externalContext = true;
    ready = true;

    printf("[WoodMetal] Contexto GLES externo conectado.\n");
    printf("[WoodMetal] GPU: %s\n", gpuRenderer);
    printf("[WoodMetal] OpenGL: %s\n", gpuVersion);
    printf("[WoodMetal] Vendor: %s\n", gpuVendor ? gpuVendor : "Unknown");

    return true;
}

bool GPU::render() {
    if (!ready) return false;

    const char* vertexSource =
        "#version 300 es\n"
        "in vec3 position;\n"
        "void main(){gl_Position=vec4(position,1.0);}\n";

    const char* fragmentSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 color;\n"
        "void main(){color=vec4(0.1,0.8,0.2,1.0);}\n";

    GLuint vs = compileShader(GL_VERTEX_SHADER,vertexSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER,fragmentSource);

    if (!vs || !fs) return false;

    program = glCreateProgram();
    glAttachShader(program,vs);
    glAttachShader(program,fs);
    glLinkProgram(program);

    GLint linked=0;
    glGetProgramiv(program,GL_LINK_STATUS,&linked);

    glDeleteShader(vs);
    glDeleteShader(fs);

    if (!linked) return false;

    const GLfloat vertices[] = {
        0.0f,0.8f,0.0f,
       -0.8f,-0.8f,0.0f,
        0.8f,-0.8f,0.0f
    };

    glGenBuffers(1,&buffer);
    glBindBuffer(GL_ARRAY_BUFFER,buffer);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

    glViewport(0,0,256,256);
    glClearColor(0.02f,0.02f,0.04f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(program);

    GLint position = glGetAttribLocation(program,"position");
    if (position < 0) return false;

    glEnableVertexAttribArray(position);
    glVertexAttribPointer(position,3,GL_FLOAT,0,0,nullptr);

    glDrawArrays(GL_TRIANGLES,0,3);
    glFinish();

    GLenum error = glGetError();

    printf("GPU draw: glDrawArrays\n");
    printf("OpenGL error: 0x%x\n",error);

    return error == GL_NO_ERROR;
}

void GPU::shutdown() {
    if (ready) {
        if (buffer) glDeleteBuffers(1,&buffer);
        if (program) glDeleteProgram(program);
    }

    // Só encerra EGL quando o contexto foi criado pelo próprio WoodMetal.
    if (!externalContext && display) {
        EGLDisplay d = static_cast<EGLDisplay>(display);
        if (surface) egl.destroySurface(d,static_cast<EGLSurface>(surface));
        if (context) egl.destroyContext(d,static_cast<EGLContext>(context));
        egl.makeCurrent(d,nullptr,nullptr,nullptr);
        egl.terminate(d);
    }

    if (glesLibrary) dlclose(glesLibrary);
    if (eglLibrary) dlclose(eglLibrary);

    eglLibrary = nullptr;
    glesLibrary = nullptr;
    display = nullptr;
    surface = nullptr;
    context = nullptr;
    externalContext = false;
    ready = false;
}

const char* GPU::renderer() { return gpuRenderer; }
const char* GPU::version() { return gpuVersion; }
const char* GPU::vendor() { return gpuVendor; }

}

namespace WoodMetal {

bool GPU::createVertexBuffer(const float* vertices, int vertexCount) {
    if (!ready || !vertices || vertexCount <= 0)
        return false;

    if (buffer)
        glDeleteBuffers(1, &buffer);

    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexCount * 3 * sizeof(float)),
        vertices,
        GL_STATIC_DRAW
    );

    return glGetError() == GL_NO_ERROR;
}

bool GPU::drawVertexBuffer(int vertexCount) {
    if (!ready || !buffer || vertexCount <= 0)
        return false;

    const char* vertexSource =
        "#version 300 es\n"
        "in vec3 position;\n"
        "void main(){gl_Position=vec4(position,1.0);}\n";

    const char* fragmentSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 color;\n"
        "void main(){color=vec4(0.1,0.8,0.2,1.0);}\n";

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (!vs || !fs)
        return false;

    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);

    GLint linked = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &linked);

    glDeleteShader(vs);
    glDeleteShader(fs);

    if (!linked) {
        glDeleteProgram(p);
        return false;
    }

    glViewport(0, 0, 256, 256);
    glClearColor(0.02f, 0.02f, 0.04f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(p);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    GLint position = glGetAttribLocation(p, "position");

    if (position < 0) {
        glDeleteProgram(p);
        return false;
    }

    glEnableVertexAttribArray(position);
    glVertexAttribPointer(
        position, 3, GL_FLOAT, 0, 0, nullptr
    );

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glFinish();

    GLenum error = glGetError();
    glDeleteProgram(p);

    printf("[WoodMetal GPU] Draw: %d vertices\n", vertexCount);
    printf("[WoodMetal GPU] GL error: 0x%x\n", error);

    return error == GL_NO_ERROR;
}

}

namespace WoodMetal {

bool GPU::drawRedCircle(const float* vertices, int vertexCount) {
    if (!ready || !vertices || vertexCount < 4)
        return false;

    GLuint circleBuffer = 0;
    glGenBuffers(1, &circleBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, circleBuffer);

    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexCount * 3 * sizeof(float)),
        vertices,
        GL_STATIC_DRAW
    );

    const char* vertexSource =
        "#version 300 es\n"
        "in vec3 position;\n"
        "void main(){gl_Position=vec4(position,1.0);}\n";

    const char* fragmentSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 color;\n"
        "void main(){color=vec4(1.0,0.0,0.0,1.0);}\n";

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        glDeleteBuffers(1, &circleBuffer);
        return false;
    }

    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);

    GLint linked = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &linked);

    glDeleteShader(vs);
    glDeleteShader(fs);

    if (!linked) {
        glDeleteProgram(p);
        glDeleteBuffers(1, &circleBuffer);
        return false;
    }

    glViewport(0, 0, 256, 256);
    glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(p);
    glBindBuffer(GL_ARRAY_BUFFER, circleBuffer);

    GLint position = glGetAttribLocation(p, "position");

    if (position < 0) {
        glDeleteProgram(p);
        glDeleteBuffers(1, &circleBuffer);
        return false;
    }

    glEnableVertexAttribArray(position);
    glVertexAttribPointer(
        position, 3, GL_FLOAT, 0, 0, nullptr
    );

    glDrawArrays(GL_TRIANGLE_FAN, 0, vertexCount);
    glFinish();

    GLenum error = glGetError();

    printf("[WoodMetal] Red circle submitted to GPU\n");
    printf("[WoodMetal] Segments: %d\n", vertexCount - 2);
    printf("[WoodMetal] OpenGL error: 0x%x\n", error);

    glDeleteProgram(p);
    glDeleteBuffers(1, &circleBuffer);

    return error == GL_NO_ERROR;
}

}
