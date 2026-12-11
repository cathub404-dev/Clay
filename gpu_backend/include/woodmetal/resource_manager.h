#pragma once

#include <cstddef>
#include <cstdint>
#include <unordered_map>

namespace WoodMetal {

using BufferID = uint32_t;

enum class BufferType {
    Vertex,
    Index
};

class ResourceManager {
public:
    bool initialize();

    BufferID createBuffer(
        BufferType type,
        const void* data,
        size_t size
    );

    bool updateBuffer(
        BufferID id,
        const void* data,
        size_t size
    );

    bool destroyBuffer(BufferID id);

    bool bindBuffer(BufferID id);

    void shutdown();

    size_t bufferCount() const;

private:
    struct Buffer {
        unsigned int glID = 0;
        BufferType type;
        size_t size = 0;
    };

    std::unordered_map<BufferID, Buffer> buffers;

    BufferID nextID = 1;
    bool ready = false;
};

}
