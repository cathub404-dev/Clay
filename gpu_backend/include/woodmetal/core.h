#pragma once

#include "woodmetal/dual_gles.h"
#include "woodmetal/resource_manager.h"
#include "woodmetal/texture_manager.h"

#include <cstddef>
#include <cstdint>

namespace WoodMetal {

class Core {
public:
    bool initialize(int glesVersion = 3);
    bool testGPU();

    BufferID createVertexBuffer(
        const float* data,
        size_t vertexCount
    );

    BufferID createIndexBuffer(
        const uint16_t* data,
        size_t indexCount
    );

    uint32_t createTexture(
        int width,
        int height,
        const uint8_t* pixels
    );

    bool destroyBuffer(BufferID id);
    bool destroyTexture(uint32_t id);

    void shutdown();

    const char* renderer();
    const char* graphicsVersion();
    const char* vendor();

    size_t bufferCount() const;
    int textureCount() const;

    bool ready() const;

private:
    DualGLES graphics;
    ResourceManager resources;
    woodmetal::TextureManager textures;

    bool initialized = false;
};

}
