#pragma once

#include <string>

namespace woodmetal {

class EGLContextBackend {
public:
    EGLContextBackend();
    ~EGLContextBackend();

    bool initialize(int width = 64, int height = 64);
    void shutdown();

    bool isInitialized() const;
    std::string getVendor() const;
    std::string getVersion() const;
    std::string getRenderer() const;

    bool clear(float r, float g, float b, float a);

private:
    struct Impl;
    Impl* impl;
};

}
