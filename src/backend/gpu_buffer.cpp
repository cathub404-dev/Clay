#include "woodmetal/backend/gpu_buffer.h"

#include "woodmetal/gles/gles2_min.h"
#include <cstdio>

namespace woodmetal {

GPUBuffer::GPUBuffer() {}

GPUBuffer::~GPUBuffer() {
    destroy();
}

bool GPUBuffer::createVertexBuffer(const void* data, size_t size) {
    if (!data || size == 0) return false;

    if (!vertexBuffer)
        glGenBuffers(1, &vertexBuffer);

    if (!vertexBuffer) return false;

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

    return glGetError() == GL_NO_ERROR;
}

bool GPUBuffer::createIndexBuffer(const void* data, size_t size) {
    if (!data || size == 0) return false;

    if (!indexBuffer)
        glGenBuffers(1, &indexBuffer);

    if (!indexBuffer) return false;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

    return glGetError() == GL_NO_ERROR;
}

void GPUBuffer::bindVertex() const {
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
}

void GPUBuffer::bindIndex() const {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
}

void GPUBuffer::destroy() {
    if (vertexBuffer) glDeleteBuffers(1, &vertexBuffer);
    if (indexBuffer) glDeleteBuffers(1, &indexBuffer);

    vertexBuffer = 0;
    indexBuffer = 0;
}

unsigned int GPUBuffer::getVertexID() const {
    return vertexBuffer;
}

unsigned int GPUBuffer::getIndexID() const {
    return indexBuffer;
}

}
