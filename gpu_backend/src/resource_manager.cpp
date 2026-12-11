#include "woodmetal/resource_manager.h"

#include <cstdio>
#include <dlfcn.h>

namespace {

using GLenum = unsigned int;
using GLuint = unsigned int;
using GLsizei = int;
using GLsizeiptr = long;
using GLint = int;

constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
constexpr GLenum GL_ELEMENT_ARRAY_BUFFER = 0x8893;
constexpr GLenum GL_STATIC_DRAW = 0x88E4;
constexpr GLenum GL_DYNAMIC_DRAW = 0x88E8;
constexpr GLenum GL_NO_ERROR = 0;

using GenBuffers = void (*)(GLsizei, GLuint*);
using BindBuffer = void (*)(GLenum, GLuint);
using BufferData = void (*)(GLenum, GLsizeiptr, const void*, GLenum);
using DeleteBuffers = void (*)(GLsizei, const GLuint*);
using GetError = GLenum (*)();

GenBuffers glGenBuffers = nullptr;
BindBuffer glBindBuffer = nullptr;
BufferData glBufferData = nullptr;
DeleteBuffers glDeleteBuffers = nullptr;
GetError glGetError = nullptr;

void* glLibrary = nullptr;

template<typename T>
bool load(const char* name, T& fn) {
    fn = reinterpret_cast<T>(dlsym(glLibrary, name));
    return fn != nullptr;
}

GLenum target(WoodMetal::BufferType type) {
    return type == WoodMetal::BufferType::Vertex
        ? GL_ARRAY_BUFFER
        : GL_ELEMENT_ARRAY_BUFFER;
}

}

namespace WoodMetal {

bool ResourceManager::initialize() {
    if (ready) return true;

    glLibrary = dlopen(
        "/system/lib/libGLESv2.so",
        RTLD_NOW
    );

    if (!glLibrary) {
        printf("Falha ao abrir GLES\n");
        return false;
    }

    bool ok =
        load("glGenBuffers", glGenBuffers) &&
        load("glBindBuffer", glBindBuffer) &&
        load("glBufferData", glBufferData) &&
        load("glDeleteBuffers", glDeleteBuffers) &&
        load("glGetError", glGetError);

    if (!ok) {
        printf("Falha ao carregar funcoes GLES\n");
        dlclose(glLibrary);
        glLibrary = nullptr;
        return false;
    }

    ready = true;
    printf("[WoodMetal] Resource Manager initialized\n");
    return true;
}

BufferID ResourceManager::createBuffer(
    BufferType type,
    const void* data,
    size_t size
) {
    if (!ready || !data || size == 0)
        return 0;

    GLuint glID = 0;
    glGenBuffers(1, &glID);

    if (!glID)
        return 0;

    GLenum glTarget = target(type);

    glBindBuffer(glTarget, glID);
    glBufferData(
        glTarget,
        static_cast<GLsizeiptr>(size),
        data,
        GL_STATIC_DRAW
    );

    if (glGetError() != GL_NO_ERROR) {
        glDeleteBuffers(1, &glID);
        return 0;
    }

    Buffer buffer;
    buffer.glID = glID;
    buffer.type = type;
    buffer.size = size;

    BufferID id = nextID++;
    buffers.emplace(id, buffer);

    printf("[WoodMetal] Buffer created: ID=%u GL=%u Size=%zu\n",
           id, glID, size);

    return id;
}

bool ResourceManager::updateBuffer(
    BufferID id,
    const void* data,
    size_t size
) {
    auto it = buffers.find(id);

    if (!ready || it == buffers.end() || !data || size == 0)
        return false;

    GLenum glTarget = target(it->second.type);

    glBindBuffer(glTarget, it->second.glID);
    glBufferData(
        glTarget,
        static_cast<GLsizeiptr>(size),
        data,
        GL_DYNAMIC_DRAW
    );

    if (glGetError() != GL_NO_ERROR)
        return false;

    it->second.size = size;
    return true;
}

bool ResourceManager::bindBuffer(BufferID id) {
    auto it = buffers.find(id);

    if (!ready || it == buffers.end())
        return false;

    glBindBuffer(
        target(it->second.type),
        it->second.glID
    );

    return glGetError() == GL_NO_ERROR;
}

bool ResourceManager::destroyBuffer(BufferID id) {
    auto it = buffers.find(id);

    if (!ready || it == buffers.end())
        return false;

    GLuint glID = it->second.glID;
    glDeleteBuffers(1, &glID);

    buffers.erase(it);

    printf("[WoodMetal] Buffer destroyed: ID=%u\n", id);
    return glGetError() == GL_NO_ERROR;
}

size_t ResourceManager::bufferCount() const {
    return buffers.size();
}

void ResourceManager::shutdown() {
    if (ready) {
        for (auto& entry : buffers) {
            GLuint id = entry.second.glID;
            glDeleteBuffers(1, &id);
        }

        buffers.clear();
    }

    ready = false;

    if (glLibrary) {
        dlclose(glLibrary);
        glLibrary = nullptr;
    }

    printf("[WoodMetal] Resource Manager shutdown\n");
}

}
