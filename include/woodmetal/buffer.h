#ifndef WOODMETAL_BUFFER_H
#define WOODMETAL_BUFFER_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace WoodMetal {

class Buffer {
public:
    explicit Buffer(size_t size);
    ~Buffer();

    bool create();
    void destroy();
    void* data();
    size_t size() const;
    bool isValid() const;

private:
    size_t bufferSize;
    std::vector<uint8_t> storage;
};

}

#endif
