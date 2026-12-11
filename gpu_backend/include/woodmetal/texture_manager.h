#pragma once

#include <cstdint>
#include <unordered_map>

namespace woodmetal {

using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLenum = unsigned int;

class TextureManager {
public:
    bool initialize();

    GLuint createTexture2D(
        int width,
        int height,
        const uint8_t* pixels
    );

    bool bind(GLuint id, int unit = 0);
    bool destroy(GLuint id);

    void shutdown();
    int textureCount() const;

private:
    using GenTextures = void (*)(GLsizei, GLuint*);
    using BindTexture = void (*)(GLenum, GLuint);
    using TexImage2D = void (*)(
        GLenum, GLint, GLint, GLsizei, GLsizei,
        GLint, GLenum, GLenum, const void*
    );
    using TexParameteri = void (*)(GLenum, GLenum, GLint);
    using DeleteTextures = void (*)(GLsizei, const GLuint*);
    using ActiveTexture = void (*)(GLenum);
    using GetError = GLenum (*)();

    void* library = nullptr;

    GenTextures glGenTextures = nullptr;
    BindTexture glBindTexture = nullptr;
    TexImage2D glTexImage2D = nullptr;
    TexParameteri glTexParameteri = nullptr;
    DeleteTextures glDeleteTextures = nullptr;
    ActiveTexture glActiveTexture = nullptr;
    GetError glGetError = nullptr;

    std::unordered_map<GLuint, GLuint> textures;
    GLuint nextId = 1;
};

}
