#pragma once

#include "egl_context.h"
#include <string>

namespace woodmetal {

class GLESDevice {
public:
    bool initialize();
    void shutdown();

    bool isReady() const;
    bool testRendering();
    bool testTriangle();

    std::string getVendor() const;
    std::string getRenderer() const;
    std::string getVersion() const;

private:
    EGLContextBackend context;
    bool ready = false;
};

}
