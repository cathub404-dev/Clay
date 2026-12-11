#include "woodmetal/core.h"

#include <cstdio>

namespace WoodMetal {

bool Core::initialize(int glesVersion) {
    if (initialized)
        return true;

    printf("\n================================\n");
    printf(" WOODMETAL 0.13 CORE\n");
    printf("================================\n");

    // 1. Criar contexto EGL/GLES.
    printf("[Core] Initializing graphics...\n");

    if (!graphics.initialize(glesVersion)) {
        printf("[Core] Graphics initialization failed\n");
        shutdown();
        return false;
    }

    // 2. Inicializar buffers.
    printf("[Core] Initializing resources...\n");

    if (!resources.initialize()) {
        printf("[Core] Resource initialization failed\n");
        shutdown();
        return false;
    }

    // 3. Inicializar texturas.
    printf("[Core] Initializing textures...\n");

    if (!textures.initialize()) {
        printf("[Core] Texture initialization failed\n");
        shutdown();
        return false;
    }

    initialized = true;

    printf("\n[Core] WoodMetal Core ready\n");
    printf("[Core] GPU: %s\n", renderer());
    printf("[Core] API: %s\n", graphicsVersion());

    return true;
}

bool Core::testGPU() {
    if (!initialized)
        return false;

    printf("\n[Core] GPU test...\n");

    return graphics.testGPU();
}

BufferID Core::createVertexBuffer(
    const float* data,
    size_t vertexCount
) {
    if (!initialized || !data || vertexCount == 0)
        return 0;

    return resources.createBuffer(
        BufferType::Vertex,
        data,
        vertexCount * 3 * sizeof(float)
    );
}

BufferID Core::createIndexBuffer(
    const uint16_t* data,
    size_t indexCount
) {
    if (!initialized || !data || indexCount == 0)
        return 0;

    return resources.createBuffer(
        BufferType::Index,
        data,
        indexCount * sizeof(uint16_t)
    );
}

uint32_t Core::createTexture(
    int width,
    int height,
    const uint8_t* pixels
) {
    if (!initialized)
        return 0;

    return textures.createTexture2D(
        width,
        height,
        pixels
    );
}

bool Core::destroyBuffer(BufferID id) {
    if (!initialized)
        return false;

    return resources.destroyBuffer(id);
}

bool Core::destroyTexture(uint32_t id) {
    if (!initialized)
        return false;

    return textures.destroy(id);
}

void Core::shutdown() {
    if (!initialized &&
        !resources.bufferCount() &&
        textures.textureCount() == 0) {
        graphics.shutdown();
        return;
    }

    printf("\n[Core] Shutting down...\n");

    // Os recursos GL devem ser destruídos
    // enquanto o contexto EGL ainda está ativo.
    textures.shutdown();
    resources.shutdown();

    graphics.shutdown();

    initialized = false;

    printf("[Core] WoodMetal shutdown complete\n");
}

const char* Core::renderer() {
    return graphics.renderer();
}

const char* Core::graphicsVersion() {
    return graphics.versionString();
}

const char* Core::vendor() {
    return graphics.vendor();
}

size_t Core::bufferCount() const {
    return resources.bufferCount();
}

int Core::textureCount() const {
    return textures.textureCount();
}

bool Core::ready() const {
    return initialized;
}

}
