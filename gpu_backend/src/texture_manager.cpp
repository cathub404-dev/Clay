#include "woodmetal/texture_manager.h"

#include <dlfcn.h>
#include <cstdio>

namespace woodmetal {

static constexpr GLenum GL_TEXTURE_2D = 0x0DE1;
static constexpr GLenum GL_RGBA = 0x1908;
static constexpr GLenum GL_UNSIGNED_BYTE = 0x1401;
static constexpr GLenum GL_TEXTURE_MIN_FILTER = 0x2801;
static constexpr GLenum GL_TEXTURE_MAG_FILTER = 0x2800;
static constexpr GLenum GL_TEXTURE_WRAP_S = 0x2802;
static constexpr GLenum GL_TEXTURE_WRAP_T = 0x2803;
static constexpr GLint GL_LINEAR = 0x2601;
static constexpr GLint GL_CLAMP_TO_EDGE = 0x812F;
static constexpr GLenum GL_TEXTURE0 = 0x84C0;

template<typename T>
static bool load(void* lib, const char* name, T& fn) {
    fn = reinterpret_cast<T>(dlsym(lib, name));
    return fn != nullptr;
}

bool TextureManager::initialize() {
    library = dlopen(
        "/system/lib/libGLESv2.so",
        RTLD_NOW | RTLD_LOCAL
    );

    if (!library) {
        printf("[WoodMetal] GLES library failed\n");
        return false;
    }

    bool ok =
        load(library, "glGenTextures", glGenTextures) &&
        load(library, "glBindTexture", glBindTexture) &&
        load(library, "glTexImage2D", glTexImage2D) &&
        load(library, "glTexParameteri", glTexParameteri) &&
        load(library, "glDeleteTextures", glDeleteTextures) &&
        load(library, "glActiveTexture", glActiveTexture) &&
        load(library, "glGetError", glGetError);

    if (!ok) {
        printf("[WoodMetal] Texture functions missing\n");
        shutdown();
        return false;
    }

    printf("[WoodMetal] Texture Manager initialized\n");
    return true;
}

GLuint TextureManager::createTexture2D(
    int width,
    int height,
    const uint8_t* pixels
) {
    if (!library || width <= 0 || height <= 0 || !pixels)
        return 0;

    GLuint glId = 0;
    glGenTextures(1, &glId);

    if (!glId)
        return 0;

    glBindTexture(GL_TEXTURE_2D, glId);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixels
    );

    if (glGetError() != 0) {
        glDeleteTextures(1, &glId);
        return 0;
    }

    GLuint id = nextId++;
    textures[id] = glId;

    printf(
        "[WoodMetal] Texture created: ID=%u GL=%u %dx%d\n",
        id, glId, width, height
    );

    return id;
}

bool TextureManager::bind(GLuint id, int unit) {
    auto it = textures.find(id);

    if (it == textures.end() || unit < 0 || unit > 7)
        return false;

    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, it->second);

    return glGetError() == 0;
}

bool TextureManager::destroy(GLuint id) {
    auto it = textures.find(id);

    if (it == textures.end())
        return false;

    GLuint glId = it->second;
    glDeleteTextures(1, &glId);
    textures.erase(it);

    printf("[WoodMetal] Texture destroyed: %u\n", id);
    return true;
}

void TextureManager::shutdown() {
    if (library && !textures.empty()) {
        for (auto& item : textures) {
            GLuint glId = item.second;
            glDeleteTextures(1, &glId);
        }
    }

    textures.clear();

    if (library)
        dlclose(library);

    library = nullptr;
    printf("[WoodMetal] Texture Manager shutdown\n");
}

int TextureManager::textureCount() const {
    return static_cast<int>(textures.size());
}

}
