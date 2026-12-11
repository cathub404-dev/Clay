#include <iostream>

#include "woodmetal/device.h"
#include "woodmetal/buffer.h"
#include "woodmetal/texture.h"

int main() {
    WoodMetal::Device device;

    if (!device.initialize()) {
        std::cerr << "Erro ao inicializar dispositivo\n";
        return 1;
    }

    std::cout << "WoodMetal 0.1\n";
    std::cout << "Device: "
              << device.getInfo().name << "\n";

    WoodMetal::Buffer buffer(1024);

    if (!buffer.create()) {
        std::cerr << "Buffer error\n";
        return 1;
    }

    std::cout << "Buffer: "
              << buffer.size() << " bytes\n";

    WoodMetal::Texture texture(
        256, 256,
        WoodMetal::TextureFormat::RGBA8
    );

    std::cout << "Texture: "
              << (texture.create() ? "OK" : "ERROR")
              << "\n";

    device.shutdown();

    return 0;
}
