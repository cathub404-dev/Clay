#include "woodmetal/core.h"

#include <cstdio>
#include <cstdint>

int main() {
    using namespace WoodMetal;

    Core core;

    if (!core.initialize(3)) {
        printf("CORE INITIALIZATION: FAILED\n");
        return 1;
    }

    printf("\n===== GPU INFORMATION =====\n");
    printf("Renderer: %s\n", core.renderer());
    printf("Vendor: %s\n", core.vendor());
    printf("Version: %s\n", core.graphicsVersion());

    const float vertices[] = {
         0.0f,  0.8f, 0.0f,
        -0.8f, -0.8f, 0.0f,
         0.8f, -0.8f, 0.0f
    };

    BufferID vertexBuffer =
        core.createVertexBuffer(vertices, 3);

    printf("\nVertex buffer: %s\n",
           vertexBuffer ? "SUCCESS" : "FAILED");

    const uint16_t indices[] = {0, 1, 2};

    BufferID indexBuffer =
        core.createIndexBuffer(indices, 3);

    printf("Index buffer: %s\n",
           indexBuffer ? "SUCCESS" : "FAILED");

    const uint8_t pixels[] = {
        255, 0, 0, 255,
        0, 255, 0, 255,
        0, 0, 255, 255,
        255, 255, 0, 255
    };

    uint32_t texture =
        core.createTexture(2, 2, pixels);

    printf("Texture: %s\n",
           texture ? "SUCCESS" : "FAILED");

    bool gpuTest = core.testGPU();

    printf("\n===== CORE STATUS =====\n");
    printf("Buffers: %zu\n", core.bufferCount());
    printf("Textures: %d\n", core.textureCount());
    printf("GPU test: %s\n",
           gpuTest ? "SUCCESS" : "FAILED");

    bool success =
        vertexBuffer &&
        indexBuffer &&
        texture &&
        gpuTest;

    core.shutdown();

    printf("\nWOODMETAL 0.13 CORE: %s\n",
           success ? "SUCCESS" : "FAILED");

    return success ? 0 : 2;
}
