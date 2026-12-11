#include "woodmetal/api.h"
#include <cstdio>

namespace WoodMetal {

bool Instance::create() {
    printf("[WoodMetal] Instance created\n");
    return true;
}

bool Device::create() {
    printf("[WoodMetal] Creating GPU device...\n");
    initialized = gpu.initialize();
    return initialized;
}

void Device::destroy() {
    if (initialized) {
        gpu.shutdown();
        initialized = false;
    }
}

PhysicalDevice Device::getPhysicalDevice() {
    PhysicalDevice result;

    if (initialized) {
        result.name = gpu.renderer();
        result.vendor = gpu.vendor();
        result.graphicsAPI = gpu.version();
    }

    return result;
}

bool Device::uploadBuffer(const float* vertices, int count) {
    return initialized && gpu.createVertexBuffer(vertices, count);
}

bool Device::draw(int count) {
    return initialized && gpu.drawVertexBuffer(count);
}

bool Buffer::create(Device& device, const float* vertices, int count) {
    if (!device.uploadBuffer(vertices, count))
        return false;

    this->count = count;
    created = true;
    printf("[WoodMetal] GPU Buffer uploaded: %d vertices\n", count);
    return true;
}

int Buffer::vertexCount() const {
    return count;
}

bool Buffer::valid() const {
    return created;
}

bool ShaderModule::create(const char* source) {
    if (!source || !*source)
        return false;

    code = source;
    compiled = true;

    printf("[WoodMetal] ShaderModule created\n");
    return true;
}

bool ShaderModule::valid() const {
    return compiled;
}

bool GraphicsPipeline::create(
    const ShaderModule& vertex,
    const ShaderModule& fragment) {

    if (!vertex.valid() || !fragment.valid())
        return false;

    created = true;
    printf("[WoodMetal] GraphicsPipeline created\n");
    return true;
}

bool GraphicsPipeline::valid() const {
    return created;
}

bool CommandBuffer::begin() {
    if (recording)
        return false;

    commands.clear();
    recording = true;
    executable = false;

    printf("[WoodMetal] CommandBuffer begin\n");
    return true;
}

void CommandBuffer::bindPipeline(GraphicsPipeline& pipeline) {
    if (!recording) return;

    commands.push_back({
        CommandType::BindPipeline, &pipeline, nullptr, 0
    });
}

void CommandBuffer::bindVertexBuffer(Buffer& buffer) {
    if (!recording) return;

    commands.push_back({
        CommandType::BindVertexBuffer, nullptr, &buffer, 0
    });
}

void CommandBuffer::draw(int vertexCount) {
    if (!recording || vertexCount <= 0) return;

    commands.push_back({
        CommandType::Draw, nullptr, nullptr, vertexCount
    });
}

bool CommandBuffer::end() {
    if (!recording)
        return false;

    recording = false;
    executable = true;

    printf("[WoodMetal] CommandBuffer end\n");
    return true;
}

Queue::Queue(Device* device) : device(device) {
    printf("[WoodMetal] Graphics Queue created\n");
}

bool Queue::submit(CommandBuffer& commands) {
    if (!device || !device->initialized || !commands.executable)
        return false;

    GraphicsPipeline* pipeline = nullptr;
    Buffer* buffer = nullptr;

    printf("[WoodMetal] Submitting command buffer\n");

    for (const auto& command : commands.commands) {
        switch (command.type) {
        case CommandType::BindPipeline:
            pipeline = command.pipeline;
            if (!pipeline || !pipeline->valid())
                return false;
            printf("[WoodMetal] BindPipeline\n");
            break;

        case CommandType::BindVertexBuffer:
            buffer = command.buffer;
            if (!buffer || !buffer->valid())
                return false;
            printf("[WoodMetal] BindVertexBuffer\n");
            break;

        case CommandType::Draw:
            if (!pipeline || !buffer ||
                command.count > buffer->vertexCount())
                return false;

            if (!device->draw(command.count))
                return false;
            break;
        }
    }

    printf("[WoodMetal] Submission complete\n");
    return true;
}

void Queue::waitIdle() {
    printf("[WoodMetal] Queue idle\n");
}

}
