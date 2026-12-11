#include "woodmetal/buffer.h"

namespace WoodMetal {

Buffer::Buffer(size_t size)
    : bufferSize(size) {}

Buffer::~Buffer() {
    destroy();
}

bool Buffer::create() {
    if (bufferSize == 0)
        return false;

    try {
        storage.resize(bufferSize, 0);
        return true;
    } catch (...) {
        return false;
    }
}

void Buffer::destroy() {
    storage.clear();
    storage.shrink_to_fit();
}

void* Buffer::data() {
    return storage.empty() ? nullptr : storage.data();
}

size_t Buffer::size() const {
    return storage.size();
}

bool Buffer::isValid() const {
    return !storage.empty();
}

}
