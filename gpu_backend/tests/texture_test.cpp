#include "woodmetal/dual_gles.h"
#include "woodmetal/texture_manager.h"

#include <cstdio>
#include <cstdint>

int main() {
    printf("\n==============================\n");
    printf(" WOODMETAL 0.11 - TEXTURES\n");
    printf("==============================\n");

    WoodMetal::DualGLES gpu;

    if (!gpu.initialize(3)) {
        printf("EGL: FAILED\n");
        return 1;
    }

    woodmetal::TextureManager textures;

    if (!textures.initialize()) {
        printf("Texture Manager: FAILED\n");
        gpu.shutdown();
        return 1;
    }

    const uint8_t pixels[] = {
        255,   0,   0, 255,
          0, 255,   0, 255,
          0,   0, 255, 255,
        255, 255,   0, 255
    };

    auto id = textures.createTexture2D(2, 2, pixels);

    printf(
        "Texture upload: %s\n",
        id ? "SUCCESS" : "FAILED"
    );

    bool bound = id && textures.bind(id);

    printf(
        "Texture bind: %s\n",
        bound ? "SUCCESS" : "FAILED"
    );

    printf(
        "Texture count: %d\n",
        textures.textureCount()
    );

    bool destroyed = id && textures.destroy(id);

    printf(
        "Texture destroy: %s\n",
        destroyed ? "SUCCESS" : "FAILED"
    );

    bool success = id && bound && destroyed &&
                   textures.textureCount() == 0;

    textures.shutdown();
    gpu.shutdown();

    printf(
        "\nWOODMETAL 0.11: %s\n",
        success ? "SUCCESS" : "FAILED"
    );

    return success ? 0 : 1;
}
