#pragma once
#include <cstddef>

namespace WoodMetal {

class GPU {
public:
    bool initialize();
    bool initializeExternal();
    bool render();
    bool createVertexBuffer(const float* vertices, int vertexCount);
    bool drawVertexBuffer(int vertexCount);
    bool drawRedCircle(const float* vertices, int vertexCount);
    void shutdown();

    const char* renderer();
    const char* version();
    const char* vendor();

private:
    void* eglLibrary = nullptr;
    void* glesLibrary = nullptr;
    void* display = nullptr;
    void* surface = nullptr;
    void* context = nullptr;

    const char* gpuRenderer = "Unknown";
    const char* gpuVersion = "Unknown";
    const char* gpuVendor = "Unknown";

    unsigned int program = 0;
    unsigned int buffer = 0;
    bool ready = false;
    bool externalContext = false;
};

}
