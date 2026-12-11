#include "woodmetal/backend/gles_device.h"
#include <cstdio>

int main() {
    std::puts("================================");
    std::puts("       WoodMetal 0.2 GPU Test");
    std::puts("================================");

    woodmetal::GLESDevice gpu;

    if (!gpu.initialize()) {
        std::puts("GPU initialization: FAILED");
        return 1;
    }

    std::puts("\n[1] EGL initialization: SUCCESS");

    if (!gpu.testRendering()) {
        std::puts("Basic rendering: FAILED");
        gpu.shutdown();
        return 2;
    }

    std::puts("\n[2] GLES clear: SUCCESS");

    if (!gpu.testTriangle()) {
        std::puts("Triangle rendering: FAILED");
        gpu.shutdown();
        return 3;
    }

    std::puts("\n[3] GLSL triangle: SUCCESS");

    gpu.shutdown();
    std::puts("\nWoodMetal 0.2 finished.");
    return 0;
}
