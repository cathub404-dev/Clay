#include "woodmetal/texture.h"

namespace WoodMetal {

Texture::Texture(uint32_t w, uint32_t h, TextureFormat f)
    : width(w), height(h), format(f) {}

bool Texture::create() {
    if (width == 0 || height == 0)
        return false;

    size_t channels = 4;

    switch (format) {
        case TextureFormat::RGBA8: channels = 4; break;
        case TextureFormat::RGB8: channels = 3; break;
        case TextureFormat::R8: channels = 1; break;
        case TextureFormat::DEPTH24: channels = 4; break;
    }

    if (width > static_cast<uint32_t>(-1) / height)
        return false;

    size_t pixelsCount = static_cast<size_t>(width) * height;

    if (pixelsCount > static_cast<size_t>(-1) / channels)
        return false;

    try {
        pixels.assign(pixelsCount * channels, 0);
        return true;
    } catch (...) {
        return false;
    }
}

void Texture::destroy() {
    pixels.clear();
    pixels.shrink_to_fit();
}

uint32_t Texture::getWidth() const {
    return width;
}

uint32_t Texture::getHeight() const {
    return height;
}

}
