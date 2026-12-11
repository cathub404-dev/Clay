#pragma once

#include <cstddef>

namespace woodmetal {

class GPUBuffer {
public:
    GPUBuffer();
    ~GPUBuffer();

    bool createVertexBuffer(const void* data, size_t size);
    bool createIndexBuffer(const void* data, size_t size);

    void bindVertex() const;
    void bindIndex() const;

    void destroy();

    unsigned int getVertexID() const;
    unsigned int getIndexID() const;

private:
    unsigned int vertexBuffer = 0;
    unsigned int indexBuffer = 0;
};

}
