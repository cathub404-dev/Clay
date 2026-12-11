#include "woodmetal/command.h"

namespace WoodMetal {

void CommandBuffer::begin() {
    commands.clear();
    recording = true;
}

void CommandBuffer::add(CommandType type, uint32_t count) {
    if (!recording)
        return;

    commands.push_back({type, count});
}

void CommandBuffer::end() {
    recording = false;
}

const std::vector<Command>& CommandBuffer::getCommands() const {
    return commands;
}

}
