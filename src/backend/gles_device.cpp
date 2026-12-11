#include "woodmetal/backend/gles_device.h"
#include "woodmetal/backend/triangle_renderer.h"
#include <cstdio>

namespace woodmetal {

bool GLESDevice::initialize() {
    ready = context.initialize(64, 64);

    if (ready) {
        std::printf("EGL Vendor: %s\n", getVendor().c_str());
        std::printf("EGL Version: %s\n", getVersion().c_str());
        std::printf("GPU Renderer: %s\n", getRenderer().c_str());
    }

    return ready;
}

void GLESDevice::shutdown() {
    context.shutdown();
    ready = false;
}

bool GLESDevice::isReady() const {
    return ready && context.isInitialized();
}

bool GLESDevice::testTriangle() {
    if (!isReady()) return false;

    TriangleRenderer renderer;
    bool result = renderer.renderAndVerify();

    std::printf("Triangle GPU test: %s\\n",
                result ? "SUCCESS" : "FAILED");
    return result;
}

bool GLESDevice::testRendering() {
    if (!isReady()) return false;

    // Off-screen clear: submits a real GLES command to the active context.
    bool result = context.clear(0.15f, 0.35f, 0.75f, 1.0f);

    std::printf("GLES clear test: %s\n",
                result ? "SUCCESS" : "FAILED");
    return result;
}

std::string GLESDevice::getVendor() const {
    return context.getVendor();
}

std::string GLESDevice::getRenderer() const {
    return context.getRenderer();
}

std::string GLESDevice::getVersion() const {
    return context.getVersion();
}

}
