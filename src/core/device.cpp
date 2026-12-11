#include "woodmetal/device.h"

namespace WoodMetal {

Device::Device() : initialized(false) {}

bool Device::initialize() {
    info.name = "WoodMetal Device";
    info.vendor = "WoodMetal Project";
    info.architecture = "ARMv7";
    info.apiVersion = 1;
    info.vendorID = 0;
    info.deviceID = 0;
    info.memorySize = 0;
    info.hardwareAccelerated = false;

    initialized = true;
    return true;
}

void Device::shutdown() {
    initialized = false;
}

const DeviceInfo& Device::getInfo() const {
    return info;
}

}
