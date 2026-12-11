#include "woodmetal/gpu.h"
#include <cstdio>

int main() {
    WoodMetal::GPU gpu;

    printf("\n==============================\n");
    printf(" WOODMETAL 0.7 - RED CIRCLE\n");
    printf("==============================\n");

    if (!gpu.initialize()) {
        printf("GPU initialization failed\n");
        return 1;
    }

    // O círculo será desenhado pelo shader na GPU.
    // 128 segmentos aproximam uma circunferência suave.

    constexpr int segments = 128;
    constexpr float radius = 0.65f;

    float vertices[(segments + 2) * 3];

    // Centro do círculo
    vertices[0] = 0.0f;
    vertices[1] = 0.0f;
    vertices[2] = 0.0f;

    for (int i = 0; i <= segments; i++) {
        float angle =
            6.28318530718f * i / segments;

        vertices[(i + 1) * 3] =
            radius * __builtin_cosf(angle);

        vertices[(i + 1) * 3 + 1] =
            radius * __builtin_sinf(angle);

        vertices[(i + 1) * 3 + 2] = 0.0f;
    }


    printf("[WoodMetal] Sending circle to GPU...\n");

    bool success = gpu.drawRedCircle(vertices, segments + 2);

    gpu.shutdown();

    printf("RED CIRCLE: %s\n",
           success ? "SUCCESS" : "FAILED");

    return success ? 0 : 3;
}
