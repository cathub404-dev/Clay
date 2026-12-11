#ifndef WOODMETAL_TEXTURE_H
#define WOODMETAL_TEXTURE_H

#include <cstdint>
#include <vector>

namespace WoodMetal {

enum class TextureFormat {
    RGBA8,
    RGB8,
    R8,
    DEPTH24
};

class Texture {
public:
    Texture(uint32_t width, uint32_t height, TextureFormat format);

    bool create();
    void destroy();
    uint32_t getWidth() const;
    uint32_t getHeight() const;

private:
    uint32_t width;
    uint32_t height;
    TextureFormat format;
    std::vector<uint8_t> pixels;
};

}

#endif
