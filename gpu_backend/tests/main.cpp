#include "woodmetal/api.h"
#include <cstdio>

int main() {
    using namespace WoodMetal;

    printf("\n================================\n");
    printf(" WOODMETAL 0.6 GPU API\n");
    printf("================================\n");

    Instance instance;
    if (!instance.create()) return 1;

    Device device;
    if (!device.create()) return 2;

    PhysicalDevice physical = device.getPhysicalDevice();

    printf("\nGPU: %s\n", physical.name.c_str());
    printf("API: %s\n", physical.graphicsAPI.c_str());

    const float vertices[] = {
         0.0f,  0.8f, 0.0f,
        -0.8f, -0.8f, 0.0f,
         0.8f, -0.8f, 0.0f
    };

    Buffer vertexBuffer;

    if (!vertexBuffer.create(device, vertices, 3)) {
        device.destroy();
        return 3;
    }

    const char* vertexSource =
        "#version 300 es\n"
        "in vec3 position;\n"
        "void main(){gl_Position=vec4(position,1.0);}\n";

    const char* fragmentSource =
        "#version 300 es\n"
        "precision highp float;\n"
        "out vec4 color;\n"
        "void main(){color=vec4(0.1,0.8,0.2,1.0);}\n";

    ShaderModule vertexShader, fragmentShader;

    if (!vertexShader.create(vertexSource) ||
        !fragmentShader.create(fragmentSource)) {
        device.destroy();
        return 4;
    }

    GraphicsPipeline pipeline;

    if (!pipeline.create(vertexShader, fragmentShader)) {
        device.destroy();
        return 5;
    }

    CommandBuffer commands;
    commands.begin();
    commands.bindPipeline(pipeline);
    commands.bindVertexBuffer(vertexBuffer);
    commands.draw(3);
    commands.end();

    Queue graphicsQueue(&device);

    bool success = graphicsQueue.submit(commands);
    graphicsQueue.waitIdle();

    printf("\nWOODMETAL 0.6: %s\n",
           success ? "SUCCESS" : "FAILED");

    device.destroy();
    return success ? 0 : 6;
}
