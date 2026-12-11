#pragma once

#include "woodmetal/gpu.h"
#include <string>
#include <vector>

namespace WoodMetal {

class Instance {
public:
    bool create();
};

class PhysicalDevice {
public:
    std::string name;
    std::string vendor;
    std::string graphicsAPI;
};

class Device;

class Buffer {
public:
    bool create(Device& device, const float* vertices, int count);
    int vertexCount() const;
    bool valid() const;

private:
    int count = 0;
    bool created = false;
};

class ShaderModule {
public:
    bool create(const char* source);
    bool valid() const;

private:
    std::string code;
    bool compiled = false;
};

class GraphicsPipeline {
public:
    bool create(const ShaderModule& vertex,
                const ShaderModule& fragment);
    bool valid() const;

private:
    bool created = false;
};

enum class CommandType {
    BindPipeline,
    BindVertexBuffer,
    Draw
};

struct RecordedCommand {
    CommandType type;
    GraphicsPipeline* pipeline = nullptr;
    Buffer* buffer = nullptr;
    int count = 0;
};

class CommandBuffer {
public:
    bool begin();
    void bindPipeline(GraphicsPipeline& pipeline);
    void bindVertexBuffer(Buffer& buffer);
    void draw(int vertexCount);
    bool end();

private:
    friend class Queue;
    std::vector<RecordedCommand> commands;
    bool recording = false;
    bool executable = false;
};

class Device {
public:
    bool create();
    void destroy();

    PhysicalDevice getPhysicalDevice();
    bool uploadBuffer(const float* vertices, int count);
    bool draw(int count);

private:
    friend class Queue;
    GPU gpu;
    bool initialized = false;
};

class Queue {
public:
    explicit Queue(Device* device);
    bool submit(CommandBuffer& commands);
    void waitIdle();

private:
    Device* device;
};

}
