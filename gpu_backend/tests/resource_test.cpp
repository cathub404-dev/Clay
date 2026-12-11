#include "woodmetal/dual_gles.h"
#include "woodmetal/resource_manager.h"

#include <cstdio>

int main() {
    printf("\n==============================\n");
    printf(" WOODMETAL 0.9 - GPU RESOURCES\n");
    printf("==============================\n");

    WoodMetal::DualGLES gpu;

    if (!gpu.initialize(3))
        return 1;

    WoodMetal::ResourceManager resources;

    if (!resources.initialize()) {
        gpu.shutdown();
        return 2;
    }

    const float vertices[] = {
         0.0f,  0.7f, 0.0f,
        -0.7f, -0.7f, 0.0f,
         0.7f, -0.7f, 0.0f
    };

    const unsigned short indices[] = {0, 1, 2};

    auto vertexBuffer = resources.createBuffer(
        WoodMetal::BufferType::Vertex,
        vertices,
        sizeof(vertices)
    );

    auto indexBuffer = resources.createBuffer(
        WoodMetal::BufferType::Index,
        indices,
        sizeof(indices)
    );

    bool ok = vertexBuffer && indexBuffer;

    printf("Vertex Buffer: %s\n", vertexBuffer ? "SUCCESS" : "FAILED");
    printf("Index Buffer: %s\n", indexBuffer ? "SUCCESS" : "FAILED");

    if (vertexBuffer)
        ok &= resources.bindBuffer(vertexBuffer);

    if (indexBuffer)
        ok &= resources.bindBuffer(indexBuffer);

    printf("Independent buffers: %s\n", ok ? "SUCCESS" : "FAILED");
    printf("Buffer count: %zu\n", resources.bufferCount());

    if (vertexBuffer)
        ok &= resources.destroyBuffer(vertexBuffer);

    if (indexBuffer)
        ok &= resources.destroyBuffer(indexBuffer);

    printf("Final buffer count: %zu\n", resources.bufferCount());

    resources.shutdown();
    gpu.shutdown();

    printf("\nWOODMETAL 0.9: %s\n", ok ? "SUCCESS" : "FAILED");

    return ok ? 0 : 3;
}
