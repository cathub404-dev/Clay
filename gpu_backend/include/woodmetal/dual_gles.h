#pragma once

namespace WoodMetal {

class DualGLES {
public:
    bool initialize(int version);
    bool testGPU();
    void shutdown();

    const char* renderer();
    const char* versionString();
    const char* vendor();

private:
    void* eglLib = nullptr;
    void* glLib = nullptr;

    void* display = nullptr;
    void* surface = nullptr;
    void* context = nullptr;

    void* getStringProc = nullptr;
    void* clearColorProc = nullptr;
    void* clearProc = nullptr;
    void* getErrorProc = nullptr;

    const char* gpuName = "Unknown";
    const char* glVersion = "Unknown";
    const char* gpuVendor = "Unknown";

    int selectedVersion = 0;
    bool ready = false;
};

}
