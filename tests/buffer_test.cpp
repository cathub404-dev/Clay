#include "woodmetal/backend/gles_device.h"
#include "woodmetal/backend/gpu_buffer.h"

#include "woodmetal/gles/gles2_min.h"
#include <cstdio>

struct Vertex {
    float x, y, z;
};

int main() {
    std::puts("===== WoodMetal 0.3 Buffer Test =====");

    woodmetal::GLESDevice device;

    if (!device.initialize()) {
        std::puts("EGL initialization FAILED");
        return 1;
    }

    const Vertex vertices[] = {
        {-0.8f, -0.8f, 0.0f},
        { 0.8f, -0.8f, 0.0f},
        { 0.0f,  0.8f, 0.0f}
    };

    const unsigned short indices[] = {0, 1, 2};

    woodmetal::GPUBuffer buffer;

    bool vertexOK = buffer.createVertexBuffer(
        vertices, sizeof(vertices));

    bool indexOK = buffer.createIndexBuffer(
        indices, sizeof(indices));

    std::printf("VBO: %s (ID %u)\n",
                vertexOK ? "SUCCESS" : "FAILED",
                buffer.getVertexID());

    std::printf("EBO: %s (ID %u)\n",
                indexOK ? "SUCCESS" : "FAILED",
                buffer.getIndexID());

    buffer.bindVertex();
    buffer.bindIndex();

    GLenum error = glGetError();

    std::printf("OpenGL error: 0x%X\n", error);

    bool success = vertexOK && indexOK && error == GL_NO_ERROR;

    buffer.destroy();
    device.shutdown();

    std::puts(success
        ? "WoodMetal 0.3: SUCCESS"
        : "WoodMetal 0.3: FAILED");

    return success ? 0 : 2;
}
