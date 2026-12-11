#include <initializer_list>
#include "woodmetal/dual_gles.h"
#include <cstdio>

int main() {
    printf("\n==============================\n");
    printf(" WOODMETAL 0.8 - DUAL GLES\n");
    printf("==============================\n");

    bool allOK = true;

    for (int version : {2, 3}) {
        printf("\n===== TEST GLES %d =====\n", version);

        WoodMetal::DualGLES gpu;

        if (!gpu.initialize(version)) {
            printf("GLES %d: FAILED\n", version);
            allOK = false;
            continue;
        }

        bool result = gpu.testGPU();
        printf("GLES %d: %s\n",
               version, result ? "SUCCESS" : "FAILED");

        if (!result) allOK = false;

        gpu.shutdown();
    }

    printf("\nWOODMETAL DUAL GLES: %s\n",
           allOK ? "SUCCESS" : "FAILED");

    return allOK ? 0 : 1;
}
