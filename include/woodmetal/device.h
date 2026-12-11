#ifndef WOODMETAL_DEVICE_H
#define WOODMETAL_DEVICE_H

#include <cstdint>
#include <string>

namespace WoodMetal {

struct DeviceInfo {
    std::string name;
    std::string vendor;
    std::string architecture;
    uint32_t apiVersion = 1;
    uint32_t vendorID = 0;
    uint32_t deviceID = 0;
    uint64_t memorySize = 0;
    bool hardwareAccelerated = false;
};

class Device {
public:
    Device();
    bool initialize();
    void shutdown();
    const DeviceInfo& getInfo() const;

private:
    DeviceInfo info;
    bool initialized;
};

}

#endif
